#!/usr/bin/env python3
"""Fold a per-file `*View` class into the real class it overlays.

usage: scripts/repo-python scripts/semantic/fold_view.py FILE VIEW OWNER [--dry-run]

OWNER is `Character`, `CharacterEx`, a roster fighter or object class
(`Komachi`, `KomachiObject`, ...) or a global base (`AnimationObject`,
`AttackObject`, ...). The view may be declared in FILE, its namesake header
or a header FILE includes. The compiler's layout reports
(/d1reportSingleClassLayout) give every view member's offset and the
owner's member at that offset, with `attack_state` and `previous_input`
expanded and array members resolved to elements; the vftables give the
owner's name for each view slot. The script then

- renames the view's members, virtual slots and bound helpers inside the
  view's method bodies and macros to the owner's names,
- maps fields read through peer pointers onto the class each pointer really
  points to, retypes peer-view locals, and rewrites calls through peers,
  through helper views at +4, through accessors computed from `this` and
  through byte offsets on a typed owner pointer,
- defines the view's methods on OWNER, declares them in OWNER's header and
  deletes the view class and its offset checks,
- rewrites the unit's keys and rel32 names and the view's link bindings.

It stops before writing when a used member has no owner member at its
offset, when a helper is bound to something it cannot place, or when a
method body declares a local with a member's name. Compile and replay
afterwards: the layout match does not check member types, and the
remaining manual cases are listed in docs/SEMANTIC_RECONSTRUCTION.md.
"""
from __future__ import annotations

import importlib.util
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(Path(__file__).resolve().parent))
from spawn_args import fix_spawn_args  # noqa: E402
# Probe sources whose layout reports describe the owner classes.
LAYOUT = ROOT / 'build/semantic/layout'
LAYOUT.mkdir(parents=True, exist_ok=True)
EXPAND = {'attack_state': 'AttackObjectState', 'previous_input': 'FighterInputSnapshotValues',
          'record': 'YoumuObjectRecord'}
FIGHTERS = set('Reimu Marisa Sakuya Alice Patchouli Youmu Remilia Yuyuko Yukari Suika Udonge '
               'Komachi Aya Iku Tenshi'.split())
# Global classes: the fighters and their object classes.
ROSTER = FIGHTERS | {f'{n}Object' for n in FIGHTERS}
# Classes outside namespace th105 that a view can fold into.
# Effect classes: AnimationObject plus a CObjectBase at +0x158.
EFFECT_OWNERS = {'EffectObjectBase', 'EffectObject', 'WeatherEffectObject', 'InfoEffectObject', 'CSelectObject'}
EFFECT_HEADER = 'battle/effects/EffectObjectHierarchy.hpp'
GLOBAL_OWNERS = ROSTER | EFFECT_OWNERS | {'AttackObject', 'AnimationObject', 'AnimationObjectBase', 'CharacterObject'}
FILLER = re.compile(r'^(unknown|pad|reserved|opaque|gap|storage|raw)_?')


def report(source: Path, cls: str) -> str:
    out = subprocess.run([str(ROOT / 'scripts/semantic/class_layout.sh'), str(source), cls],
                         capture_output=True, text=True)
    return out.stdout


def parse_class(text: str, cls: str):
    """Return ([(offset, depth, type, name)], {slot: name}) for one class block."""
    lines = text.split('\n')
    start = next((i for i, l in enumerate(lines) if re.match(r'class %s\tsize\(' % re.escape(cls), l)), None)
    if start is None:
        raise SystemExit(f'no layout for {cls}')
    members = []
    for line in lines[start + 1:]:
        if line.startswith('class ') or line.startswith(f'{cls}::$vftable'):
            break
        m = re.match(r'\s*(\d+)\s*((?:\|\s*)+)(.+)$', line)
        if not m:
            continue
        body = m.group(3).strip()
        if body.startswith(('+---', '<alignment', '{vfptr}')):
            continue
        tm = re.match(r'(?:(.+?)\s+)?(\w+)$', body)
        if tm:
            members.append((int(m.group(1)), (tm.group(1) or '').strip(), tm.group(2)))
    slots = {}
    vt = next((i for i, l in enumerate(lines) if l.startswith(f'{cls}::$vftable@')), None)
    if vt is not None:
        for line in lines[vt + 1:]:
            m = re.match(r'\s*(\d+)\s*\|\s*&(\w+)::(\S+)', line)
            if m:
                slots[int(m.group(1))] = m.group(3)
            elif line.strip() == '':
                break
    return members, slots


def owner_members(owner: str):
    probe = LAYOUT / f'owner_{owner}.cpp'
    header = (EFFECT_HEADER if owner in EFFECT_OWNERS
              else 'characters/RosterObjectPools.hpp' if owner.endswith('Object') and owner in ROSTER
              else 'characters/RosterFighters.hpp' if owner in ROSTER else 'characters/CharacterEx.hpp')
    probe.write_text(f'#include "{header}"\nint probe_size = sizeof(th105::{owner}) ;\n'
                     if owner not in GLOBAL_OWNERS else f'#include "{header}"\nint probe_size = sizeof({owner});\n')
    members, slots = parse_class(report(probe, owner), owner)
    expanded = []
    for offset, typ, name in members:
        expanded.append((offset, typ, name))
        if name in EXPAND:
            sub = LAYOUT / f'sub_{EXPAND[name]}.cpp'
            sub.write_text(f'#include "{header}"\nint probe_size = sizeof({EXPAND[name]});\n'
                           if EXPAND[name] == 'AttackObjectState' else
                           f'#include "{header}"\nint probe_size = sizeof(th105::{EXPAND[name]});\n')
            inner, _ = parse_class(report(sub, EXPAND[name]), EXPAND[name])
            expanded += [(offset + o, t, f'{name}.{n}') for o, t, n in inner]
    return expanded, slots


def wrap_byte_calls(text: str, name: str) -> str:
    """Wrap each call `name(...)` not already cast in static_cast<unsigned char>."""
    out, pos = [], 0
    for m in re.finditer(r'(?<![\w.>])%s\s*\(' % re.escape(name), text):
        if m.start() < pos:
            continue
        if re.search(r'static_cast<unsigned char>\(\s*$|\(unsigned char\)\s*$', text[max(0, m.start() - 40):m.start()]):
            continue
        depth, i = 1, m.end()
        while depth:
            depth += {'(': 1, ')': -1}.get(text[i], 0)
            i += 1
        out.append(text[pos:m.start()] + f'static_cast<unsigned char>({text[m.start():i]})')
        pos = i
    out.append(text[pos:])
    return ''.join(out)


def owner_header(owner: str) -> Path:
    if owner in ROSTER:
        fighter = owner[:-len('Object')] if owner.endswith('Object') else owner
        return ROOT / 'src/characters' / fighter.lower() / f'{owner}.hpp'
    if owner in ('Character', 'CharacterEx'):
        return ROOT / 'src/characters' / f'{owner}.hpp'
    if owner in EFFECT_OWNERS:
        return ROOT / 'src' / EFFECT_HEADER
    return ROOT / 'src/battle/animation/AttackObject.hpp'


def hoist_inline_methods(text: str, view: str, place: bool = True, inherited=lambda name, params: False):
    """Turn methods defined inside the view's class body into out-of-class
    `inline View::name` definitions right after the class. A method the
    owner already inherits (same name and parameters) is dropped."""
    span = class_span(text, view)
    if span is None:
        return text if place else (text, [])
    decl = text[span[0]:span[1]]
    open_brace = decl.index('{') + 1
    out, defs, i, depth = [decl[:open_brace]], [], open_brace, 1
    head = re.compile(r'([ \t]*)(?:(?:public|private|protected)\s*:\s*)?((?:(?:static|inline|__forceinline|virtual)\s+)*'
                      r'[\w:<>*&\s]+?\b(~?\w+)\s*\(([^;{}]*)\)\s*(const)?)\s*\{')
    while i < len(decl):
        m = head.match(decl, i) if depth == 1 else None
        if m and m.group(3) not in ('if', 'for', 'while', 'switch'):
            j, d = m.end(), 1
            while d:
                d += {'{': 1, '}': -1}.get(decl[j], 0)
                j += 1
            sig = m.group(2).strip()
            name = m.group(3)
            ret = re.sub(r'\s+', ' ', sig[:sig.rfind(name)]).strip()
            ret = re.sub(r'^(?:(?:public|private|protected)\s*:\s*)+', '', ret)
            params = m.group(4)
            const = ' const' if m.group(5) else ''
            body = decl[m.end() - 1:j]
            if inherited(name, params):
                i = j
                continue
            out.append(f'\n    {ret} {name}({params}){const};')
            prefix = '' if re.search(r'\b(?:inline|__forceinline)\b', ret) else 'inline '
            def_params = re.sub(r'\s*=\s*[^,]+', '', params)
            defs.append(f'{prefix}{ret} {view}::{name}({def_params}){const}\n{body}\n')
            i = j
            continue
        ch = decl[i]
        depth += {'{': 1, '}': -1}.get(ch, 0)
        out.append(ch)
        i += 1
    new_decl = ''.join(out)
    if not place:
        return text[:span[0]] + new_decl + text[span[1]:], defs
    if not defs:
        return text
    return text[:span[0]] + new_decl + '\n\n' + '\n'.join(defs) + text[span[1]:]


def declared_type(cls, member: str, text: str) -> str | None:
    """The scalar type a member is declared with, inside class cls if given."""
    if cls:
        span = class_span(text, cls)
        if span is None:
            return None
        text = text[span[0]:span[1]]
    m = re.search(r'^\s*((?:signed |unsigned )?(?:char|short|int|long|float|double|unsigned))\s+%s\s*;'
                  % re.escape(member), text, re.M)
    if not m:
        return None
    return {'signed short': 'short', 'unsigned int': 'unsigned', 'signed int': 'int'}.get(m.group(1), m.group(1))


def view_header(source: Path, view: str) -> Path:
    """The header declaring the view: the source's namesake, or one it includes."""
    sibling = source.with_suffix('.hpp')
    pattern = re.compile(r'^[ \t]*(?:class|struct)\s+%s\b[^;]*$' % re.escape(view), re.M)
    if sibling.exists() and pattern.search(sibling.read_text()):
        return sibling
    for inc in re.findall(r'^#include "([^"]+)"', source.read_text(), re.M):
        for base in (source.parent, ROOT / 'src'):
            path = base / inc
            if path.exists() and pattern.search(path.read_text()):
                return path
    return sibling


def class_span(text: str, view: str):
    m = re.search(r'^[ \t]*(?:class|struct)\s+%s\b[^;{]*\{' % re.escape(view), text, re.M)
    if not m:
        return None
    depth, i = 1, m.end()
    while depth:
        depth += {'{': 1, '}': -1}.get(text[i], 0)
        i += 1
    end = text.index(';', i) + 1
    return m.start(), end


def body_spans(text: str, view: str):
    """Spans of `RET VIEW::name(...) { ... }` definitions, from signature to closing brace."""
    spans = []
    for m in re.finditer(r'\b%s::(~?\w+)\s*\(' % re.escape(view), text):
        line_head = text[text.rfind('\n', 0, m.start()) + 1:m.start()]
        if line_head.lstrip().startswith('#') or '(' in line_head or '=' in line_head:
            continue    # a qualified call, not a definition
        brace = text.find('{', m.end())
        semi = text.find(';', m.end())
        if brace < 0 or (0 <= semi < brace and text[m.end():semi].count(')') >= 1 and '{' not in text[m.end():semi]):
            if semi < brace:
                continue
        depth, i = 1, brace + 1
        while depth:
            depth += {'{': 1, '}': -1}.get(text[i], 0)
            i += 1
        line_start = text.rfind('\n', 0, m.start()) + 1
        spans.append((m.group(1), line_start, i))
    return spans


def aliases():
    sys.path.insert(0, str(ROOT / 'scripts'))
    spec = importlib.util.spec_from_file_location('pgl', ROOT / 'scripts/probe-game-link.py')
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module.LINK_ALIASES


DECL_HEADERS = ['src/characters/Character.hpp', 'src/characters/CharacterEx.hpp',
                'src/characters/RosterObjectBase.hpp', 'src/characters/CharacterObject.hpp',
                'src/battle/animation/AttackObject.hpp',
                'src/battle/animation/AnimationAuxiliarySprite.hpp', 'src/' + EFFECT_HEADER]
SCALAR_SIZES = {'char': 1, 'signed char': 1, 'unsigned char': 1, 'short': 2, 'unsigned short': 2,
                'int': 4, 'unsigned': 4, 'unsigned int': 4, 'float': 4}


def declared_pointee(member: str, extra: str = '') -> str | None:
    """The class a member pointer is declared to point at, from the headers."""
    last = member.split('.')[-1]
    text = extra + ''.join((ROOT / p).read_text() for p in DECL_HEADERS if (ROOT / p).exists())
    m = re.search(r'^\s*(?:const\s+)?(?:class\s+|struct\s+)?([\w:]+)\s*\*\s*%s\s*;' % re.escape(last), text, re.M)
    return m.group(1).split('::')[-1] if m else None


_LAYOUTS = {}


def class_layout(cls: str):
    """(by_offset, array_element) for a class the owner points at."""
    if cls in _LAYOUTS:
        return _LAYOUTS[cls]
    if cls in ('Character', 'CharacterEx') or cls in ROSTER:
        members, _ = owner_members(cls)
    else:
        probe = LAYOUT / f'pointee_{cls}.cpp'
        qualified = cls if cls in ('AttackObject', 'AnimationObject', 'AnimationObjectBase') or cls in EFFECT_OWNERS else f'th105::{cls}'
        probe.write_text('#include "characters/RosterObjectPools.hpp"\n'
                         '#include "characters/RosterFighters.hpp"\n'
                         '#include "battle/animation/AnimationAuxiliarySprite.hpp"\n'
                         '#include "%s"\n' % EFFECT_HEADER +
                         f'int probe_size = sizeof({qualified});\n')
        members, _ = parse_class(report(probe, cls), cls)
    by_offset = {}
    for o, t, n in members:
        by_offset.setdefault(o, []).append((t, n))
    starts = {n: o for o, t, n in members}
    text = ''.join((ROOT / p).read_text() for p in DECL_HEADERS if (ROOT / p).exists())
    if cls in ROSTER and owner_header(cls).exists():
        text += owner_header(cls).read_text()
    arrays = []
    for m in re.finditer(r'^\s*((?:signed |unsigned )?(?:char|short|int|float|unsigned))\s+(\w+)((?:\[\w+\])+);',
                         text, re.M):
        if m.group(2) in starts:
            dims = [int(d, 0) for d in re.findall(r'\[(\w+)\]', m.group(3))]
            arrays.append((starts[m.group(2)], m.group(2), SCALAR_SIZES[m.group(1)], dims))

    def element(offset):
        for base, name, size, dims in arrays:
            total = size
            for d in dims:
                total *= d
            if base <= offset < base + total and (offset - base) % size == 0:
                index, parts = (offset - base) // size, []
                for d in reversed(dims):
                    parts.append(index % d)
                    index //= d
                return name + ''.join(f'[{p}]' for p in reversed(parts))
        return None
    _LAYOUTS[cls] = (by_offset, element)
    return _LAYOUTS[cls]


def main() -> int:
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    dry = '--dry-run' in sys.argv
    source, view, owner = ROOT / args[0], args[1], args[2]
    base_text = ''.join((ROOT / p).read_text() for p in DECL_HEADERS if (ROOT / p).exists())

    def inherited(name, params):
        return bool(re.search(r'\b(?:void|int|bool|unsigned char|float)\s+%s\s*\(\s*%s\s*\)\s*(?:const\s*)?[{;]'
                              % (re.escape(name), re.escape(params.strip())), base_text))
    # Inline accessors that only compute an address from this: a field at a
    # fixed offset, the object itself, or its AnimationObjectBase at +4.
    source_text = source.read_text() + (view_header(source, view).read_text()
                                        if view_header(source, view).exists() else '')
    accessors = {}
    accessor_types = {}
    for am in re.finditer(r'(\w[\w\s]*?)\s*([&*])\s*(\w+)\s*\(\s*\)\s*\{\s*return\s*(\*?)\s*reinterpret_cast<\s*(?:const\s+)?(\w+)\s*\*\s*>\(\s*'
                          r'(?:reinterpret_cast<\s*unsigned char\s*\*\s*>\(\s*this\s*\)\s*\+\s*(0x[0-9a-fA-F]+|\d+)|this)\s*\)\s*;\s*\}',
                          source_text):
        kind, name, deref, typ, offset = am.group(2), am.group(3), am.group(4), am.group(5), am.group(6)
        offset = int(offset, 0) if offset else 0
        if kind == '&' and deref:
            accessors[name] = ('field', offset)
        elif kind == '*' and not deref and (offset == 0 or (offset == 4 and typ == 'AnimationObjectBase')):
            accessors[name] = ('self', offset)
            accessor_types[name] = typ

    def inherited(name, params, base=inherited):
        return name in accessors or base(name, params)
    text = hoist_inline_methods(source.read_text(), view, inherited=inherited)
    sibling = view_header(source, view)
    pending_header = None
    if class_span(text, view) is None and sibling.exists() and not dry:
        # The view lives in the header: its inline helpers move to the source.
        htext0 = sibling.read_text()
        new_header, defs = hoist_inline_methods(htext0, view, place=False, inherited=inherited)
        if new_header != htext0 and not defs:
            pending_header = new_header
        if defs:
            pending_header = new_header
            body_at = re.search(r'^\S[^\n;]*\b%s::\w+\s*\(' % re.escape(view), text, re.M)
            insert = body_at.start() if body_at else len(text)
            text = text[:insert] + '\n'.join(defs) + '\n' + text[insert:]
    vmembers, vslots = parse_class(report(source, view), view)
    # A view embedded at offset 0 is the object itself: use its fields directly.
    self_embedded = []
    embedded_types = {name: typ for typ, name in re.findall(r'^\s*(\w+)\s+(\w+)\s*;', text + (pending_header or ''), re.M)}
    if view_header(source, view).exists():
        embedded_types.update({name: typ for typ, name in re.findall(
            r'^\s*(\w+)\s+(\w+)\s*;', view_header(source, view).read_text(), re.M)})
    for o, t, n in list(vmembers):
        etype = embedded_types.get(n)
        if o == 0 and etype and etype[0].isupper() and etype != view:
            inner, _ = parse_class(report(source, etype), etype)
            if inner:
                self_embedded.append(n)
                vmembers += [(o2, t2, n2) for o2, t2, n2 in inner]
    omembers, oslots = owner_members(owner)
    by_offset: dict[int, list[tuple[str, str]]] = {}
    for o, t, n in omembers:
        by_offset.setdefault(o, []).append((t, n))

    header = view_header(source, view)
    span = class_span(text, view)
    htext = None
    if span is None and header.exists():
        htext = pending_header if pending_header is not None else header.read_text()
        hspan = class_span(htext, view)
        if hspan is None:
            raise SystemExit(f'{view} is defined in neither {source.name} nor {header.name}')
        decl = htext[hspan[0]:hspan[1]]
    else:
        decl = text[span[0]:span[1]]
    bodies = body_spans(text, view)
    used_text = ''.join(text[s:e] for _, s, e in bodies) + ''.join(
        re.findall(r'^#define (?:[^\n]*\\\n)*[^\n]*', text, re.M))

    # Owner arrays of scalars, for view members that name one element.
    sizes = {'char': 1, 'signed char': 1, 'unsigned char': 1, 'short': 2, 'unsigned short': 2,
             'int': 4, 'unsigned': 4, 'unsigned int': 4, 'float': 4}
    arrays = []
    header_text = ''.join(p.read_text() for p in (ROOT / 'src/characters/Character.hpp',
                                                   ROOT / 'src/characters/CharacterEx.hpp',
                                                   owner_header(owner)) if p.exists())
    starts = {n: o for o, t, n in omembers}
    header_text += ''.join((ROOT / p).read_text() for p in ('src/battle/fighter/FighterInputSnapshot.hpp',)
                           if (ROOT / p).exists())
    for m in re.finditer(r'^\s*((?:signed |unsigned )?(?:char|short|int|float|unsigned))\s+(\w+)((?:\[\w+\])+);',
                         header_text, re.M):
        # A top-level array, or one inside an expanded member (previous_input.buttons).
        for full in [n for n in starts if n == m.group(2) or n.endswith('.' + m.group(2))]:
            dims = [int(d, 0) for d in re.findall(r'\[(\w+)\]', m.group(3))]
            if (starts[full], full, sizes[m.group(1)], dims) not in arrays:
                arrays.append((starts[full], full, sizes[m.group(1)], dims))

    def array_element(offset):
        for base, name, size, dims in arrays:
            total = size
            for d in dims:
                total *= d
            if base <= offset < base + total and (offset - base) % size == 0:
                index, parts = (offset - base) // size, []
                for d in reversed(dims):
                    parts.append(index % d)
                    index //= d
                return name + ''.join(f'[{p}]' for p in reversed(parts))
        return None

    renames: dict[str, str] = {}
    qualifier_drops: set[str] = set(self_embedded)
    problems = []
    for o, t, n in vmembers:
        if n in self_embedded or FILLER.match(n) or not re.search(r'\b%s\b' % n, used_text):
            continue
        cands = by_offset.get(o, [])
        named = [c for c in cands if c[1] == n or c[1].endswith('.' + n)]
        if named:
            if named[0][1] != n:
                renames[n] = named[0][1]
            continue
        if t.endswith('BattleEnvironment'):
            qualifier_drops.add(n)    # the Environment base: call its methods directly
            continue
        if t.endswith('AnimationSpriteState') and o == 4:
            qualifier_drops.add(n)    # AnimationObjectBase declares these fields itself
            continue
        same = [c for c in cands if c[0] == t]
        pick = (same or cands or [None])[0]
        if pick is None:
            element = array_element(o)
            if element:
                renames[n] = element
                continue
            if not re.search(r'(?<!->)(?<!->\s)\b%s\b' % re.escape(n),
                             re.sub(r'->\s*%s\b' % re.escape(n), '', used_text)):
                continue    # only read through a pointer to another class
            problems.append(f'member {n} at {o:#x} ({t}) has no owner member')
            continue
        # prefer the most nested name of matching type (a field inside attack_state over the subobject)
        nested = [c for c in (same or cands) if '.' in c[1]]
        pick = nested[0] if nested and not same else pick
        if same:
            nested_same = [c for c in same if '.' in c[1]]
            pick = nested_same[0] if nested_same else same[0]
        if pick[1] in {a[1] for a in arrays} and not re.search(r'\b%s\s*\[' % re.escape(n), decl):
            element = array_element(o)
            if element and element != n:
                renames[n] = element
            continue
        if pick[1] != n:
            renames[n] = pick[1]
        if pick[0] != t:
            problems.append(f'note: {n} at {o:#x}: view {t}, owner {pick[0]}')

    # A helper view at +4 (a member, or a MOTION-style macro casting this+4)
    # whose methods bind to AnimationObjectBase: call the base's own method.
    base4 = {}
    member_types = {name: typ for typ, name in re.findall(r'^\s*(\w+View)\s+(\w+)\s*;', decl + text + (htext or ''), re.M)}
    for o, t, n in vmembers:
        if o == 4 and not t.endswith('AnimationSpriteState'):
            base4[r'(?<![\w.>])%s\s*\.\s*' % re.escape(n)] = t.split('::')[-1]
    # Any other embedded helper view whose methods bind to plain free functions.
    free_helper_members = {}
    for o, t, n in vmembers:
        mt = member_types.get(n)
        if o != 4 and mt:
            free_helper_members[r'(?<![\w.>])%s\s*\.\s*' % re.escape(n)] = mt
    base4_macros = []
    for m in re.finditer(r'^#define (\w+)\s+reinterpret_cast<(\w+)\s*\*>\(\s*reinterpret_cast<unsigned char\s*\*>\(this\)\s*\+\s*4\s*\)[ \t]*$',
                         text, re.M):
        base4[r'(?<![\w.>])%s\s*->\s*' % m.group(1)] = m.group(2)
        base4_macros.append(m.group(1))
    base_calls = []
    free_symbols_base = {}
    helper_members_used = set()
    for acc, typ in base4.items():
        for v, o in aliases():
            vm = re.match(r'\?(\w+)@%s@(?:th105@)?@' % re.escape(typ), v)
            om = (re.match(r'\?(\w+)@AnimationObjectBase@@', o)
                  or re.match(r'\?(\w+)@th105@@Y[AG](?!\w*PAV)', o))    # or a free function of plain values
            if vm and om:
                base_calls.append((acc + re.escape(vm.group(1)) + r'\s*\(', om.group(1) + '('))
                free_symbols_base[v] = o
                free_symbols_base[f'{typ}_{vm.group(1)}'] = o

    for acc, typ in free_helper_members.items():
        for v, o in aliases():
            vm = re.match(r'\?(\w+)@%s@(?:th105@)?@' % re.escape(typ), v)
            om = re.match(r'\?(\w+)@th105@@Y[AG](?!\w*PAV)', o)
            if vm and om:
                base_calls.append((acc + re.escape(vm.group(1)) + r'\s*\(', om.group(1) + '('))
                free_symbols_base[v] = o
                free_symbols_base[f'{typ}_{vm.group(1)}'] = o
                helper_members_used.add(acc)

    def apply_accessors(chunk):
        for name, (kind, offset) in accessors.items():
            if kind == 'self' and accessor_types.get(name) not in (None, view, 'AnimationObjectBase', owner):
                # Fields of the other view the accessor returns, by offset.
                typ = accessor_types[name]
                for o, t, n in parse_class(report(source, typ), typ)[0]:
                    cands = [c for c in by_offset.get(o + offset, [])
                             if not c[1].endswith(('attack_state', 'previous_input'))]
                    named = [c for c in cands if c[1] == n or c[1].endswith('.' + n)]
                    pick = (named or cands or [None])[0]
                    if pick:
                        chunk = re.sub(r'(?<![\w.>])(%s\s*\(\s*\)\s*->\s*)%s\b' % (re.escape(name), re.escape(n)),
                                       r'\g<1>' + pick[1], chunk)
            if kind == 'self':
                chunk = re.sub(r'(?<![\w.>])%s\s*\(\s*\)\s*->\s*' % re.escape(name), '', chunk)
                chunk = re.sub(r'(?<![\w.>])%s\s*\(\s*\)' % re.escape(name), 'this', chunk)
            else:
                cands = [c for c in by_offset.get(offset, []) if not c[1].endswith(('attack_state', 'previous_input'))]
                if cands:
                    chunk = re.sub(r'(?<![\w.>])%s\s*\(\s*\)' % re.escape(name), cands[0][1], chunk)
        return chunk

    def byte_offset_fields(chunk):
        # *reinterpret_cast<T *>(pointer + 0xNNN) on an owner pointer member
        # whose class is known: name the field (the view had a byte pointer).
        def field(m):
            pointer, offset = m.group(2), int(m.group(3), 16)
            pointee = declared_pointee(renames.get(pointer, pointer), header_text)
            if pointee == 'FighterType' and owner.endswith('Object'):
                pointee = owner[:-len('Object')]
            if not pointee:
                return m.group(0)
            p_by_offset, p_element = class_layout(pointee)
            element = p_element(offset)
            if element:
                return f'{pointer}->{element}'
            cands = [c for c in p_by_offset.get(offset, []) if '.' not in c[1] or c[1].startswith('attack_state.')]
            return f'{pointer}->{cands[0][1]}' if cands else m.group(0)
        return re.sub(r'\*\s*reinterpret_cast<((?:signed |unsigned )?\w+)\s*\*>\(\s*(\w+)\s*\+\s*(0x[0-9a-fA-F]+)\s*\)',
                      field, chunk)

    def apply_base_calls(chunk):
        chunk = byte_offset_fields(chunk)
        for pattern, replacement in base_calls:
            chunk = re.sub(pattern, replacement, chunk)
        return chunk

    # Members that point at another view of the same object (an opponent
    # view, say): map that view's fields onto the owner's names as well.
    peer_renames: dict[str, dict[str, str]] = {}
    peer_calls: list[tuple[str, str, str]] = []
    peer_locals: list[tuple[str, str, str]] = []
    free_symbols = {}
    self_renames: dict[str, str] = {}
    vnames = {n for _, _, n in vmembers}
    peer_decls = []
    for ptype, pname in re.findall(r'^\s*(\w+View|%s)\s*\*\s*(\w+);' % re.escape(view), decl + text + (htext or ''), re.M):
        if pname in vnames and (ptype, pname) not in peer_decls:
            peer_decls.append((ptype, pname))
    peer_types = {ptype for ptype, _ in peer_decls}
    for ptype, pname in peer_decls:
        if ptype == view:
            target = declared_pointee(renames.get(pname, pname), header_text)
            if target == 'FighterType' and owner.endswith('Object'):
                target = owner[:-len('Object')]
            if target == 'ObjectType':
                target = owner
            if not target or target == owner or target in ('CharacterObject',) or target.endswith('Object'):
                # A pointer to another object of the same layout: its members
                # take the same names as this one's.
                self_renames[renames.get(pname, pname)] = pname
                continue
        if pname not in renames and not re.search(r'\b%s\s*->' % pname, used_text):
            continue
        pmembers, _ = parse_class(report(source, ptype), ptype)
        # The pointer member and any local declared with the peer's type.
        pnames = '|'.join([pname] + sorted(set(re.findall(
            r'\b%s\s*\*\s*(?:const\s+)?(\w+)\s*[=;]' % re.escape(ptype), used_text))))
        pointee = declared_pointee(renames.get(pname, pname), header_text)
        if pointee == 'FighterType' and owner.endswith('Object'):
            pointee = owner[:-len('Object')]
        if pointee == 'ObjectType':
            pointee = owner
        if pointee and pointee != owner:
            p_by_offset, p_element = class_layout(pointee)
        else:
            p_by_offset, p_element = by_offset, array_element
        pmap = {}
        for o, t, n in pmembers:
            if FILLER.match(n) or not re.search(r'(?:%s)\s*->\s*%s\b' % (pnames, n), used_text):
                continue
            cands = [c for c in p_by_offset.get(o, []) if not c[1].endswith(('attack_state', 'previous_input'))]
            if len(cands) > 1:
                # A union: keep the members declared with the view's type.
                vtype = declared_type(ptype, n, text + (htext or ''))
                typed = [c for c in cands if vtype and declared_type(None, c[1].split('.')[-1], base_text) == vtype]
                cands = typed or cands
            named = [c for c in cands if c[1] == n or c[1].endswith('.' + n)]
            cands = named or cands
            if not cands:
                element = p_element(o)
                if element:
                    pmap[n] = element
                    continue
                problems.append(f'peer {ptype}.{n} at {o:#x} has no member in {pointee or owner}')
                continue
            element = p_element(o)
            if element and re.search(r'->\s*%s\s*\[' % re.escape(n), used_text) and element.endswith('[0]'):
                pmap[n] = element[:-3]    # the view's array is the owner's array
                continue
            if element and cands and element.split('[')[0] == cands[0][1].split('.')[-1]:
                pmap[n] = element    # one element of an owner array
                continue
            if cands[0][1] != n:
                pmap[n] = cands[0][1]
        peer_renames[renames.get(pname, pname)] = pmap
        if pointee:
            qualified = (f'::{pointee}' if pointee in ROSTER else
                         pointee if pointee in ('AttackObject', 'AnimationObject', 'AnimationObjectBase')
                         else f'th105::{pointee}')
            peer_locals.append((ptype, qualified, renames.get(pname, pname)))
        # Methods called through the peer: bound to a free function taking the
        # object (call it with the pointer) or to a method of another name.
        for v, o in aliases():
            vm = re.match(r'\?(\w+)@%s@th105@@' % re.escape(ptype), v)
            if not vm or not re.search(r'(?:%s)\s*->\s*%s\s*\(' % (pnames, vm.group(1)), used_text):
                continue
            fm = re.match(r'\?(\w+)@th105@@YI\w*PAV(?:Character@1|AnimationObject@)@', o)
            mm = re.match(r'\?(\w+)@(\w+)@', o)
            if fm:
                peer_calls.append((renames.get(pname, pname), vm.group(1), fm.group(1)))
                free_symbols[v] = o
            elif mm and mm.group(2) in ('Character', 'CharacterEx', 'AttackObject', 'AnimationObject',
                                        'AnimationObjectBase', pointee or ''):
                if mm.group(1) != vm.group(1):
                    pmap[vm.group(1)] = mm.group(1)
            else:
                problems.append(f'peer {ptype}.{vm.group(1)} is bound to {o}')


    for slot, name in vslots.items():
        if slot in oslots and oslots[slot] != name and re.search(r'\b%s\s*\(' % name, used_text):
            if name in renames:
                problems.append(f'slot name {name} collides with a member')
            renames[name] = oslots[slot]

    defined = {name for name, _, _ in bodies}
    # A view method bound to an owner method of another name (a virtual
    # override, typically) takes the owner's name.
    owner_names = {}
    for v, o in aliases():
        vm = re.match(r'\?(\w+)@%s@(?:th105@)?@' % re.escape(owner), v)
        om = re.match(r'\?(\w+)@%s@th105@@' % re.escape(view), o)
        if vm and om and om.group(1) in defined and vm.group(1) != om.group(1):
            owner_names[om.group(1)] = vm.group(1)
    bound = {}
    for v, o in aliases():
        m = re.match(r'\?(\w+)@%s@th105@@' % re.escape(view), v)
        if m:
            bound[m.group(1)] = o
    helper_keys = {}
    free_calls: dict[str, str] = {}
    for name, target in bound.items():
        if name in defined:
            continue
        tm = re.match(r'\?(\w+)@\?\$CharacterObjectEx@V(\w+)@@V\2Object@@@@', target)
        if tm and owner == f'{tm.group(2)}Object':
            if tm.group(1) != name:
                renames[name] = tm.group(1)
            helper_keys[name] = target
            continue
        om = re.match(r'\?(\w+)@(\w+)@(th105@)?@', target)
        owned = om and ((om.group(2) in ('Character', 'CharacterEx') and om.group(3))
                        or (om.group(2) in ('AttackObject', 'AnimationObject', 'AnimationObjectBase',
                                            'CharacterObject') and not om.group(3))
                        or (om.group(2) == owner and (owner in GLOBAL_OWNERS) != bool(om.group(3))))
        if owned:
            if om.group(1) != name:
                renames[name] = om.group(1)
            helper_keys[name] = target
        elif re.match(r'\?(\w+)@th105@@YI\w*PAV(?:Character@1|AnimationObject@)@', target):
            free_calls[name] = re.match(r'\?(\w+)@', target).group(1)
            helper_keys[name] = target
        elif re.search(r'\b%s\s*\(' % name, used_text):
            problems.append(f'helper {name} is bound to {target}')

    # Locals that point at another object of the view's layout.
    for local in re.findall(r'\b%s\s*\*\s*(?:const\s+)?(\w+)\s*=' % re.escape(view), used_text):
        self_renames[local] = local
    # Accessors that return another object of the view's layout (`peer()`).
    for accessor in re.findall(r'\b%s\s*\*\s*(\w+)\s*\(\s*\)' % re.escape(view), decl):
        self_renames[accessor + '()'] = accessor
    for pointer in self_renames:
        peer_renames[pointer] = dict(renames)

    # Byte members the view read unsigned where the owner declares them
    # signed: their reads as call arguments keep the zero extension.
    byte_args = set()
    for name in re.findall(r'^\s*unsigned char\s+(\w+)\s*;', decl, re.M):
        final = renames.get(name, name)
        if re.search(r'^\s*signed char\s+%s\s*;' % re.escape(final.split('.')[-1]), header_text + ''.join(
                p.read_text() for p in [ROOT / 'src/battle/animation/AttackObject.hpp']), re.M):
            byte_args.add(final)

    # Free functions declared on a view pointer and bound to the same function
    # on Character: call the target by its own name.
    free_renames = {}
    narrow_calls = set()
    for v, o in aliases():
        vm = re.match(r'\?(\w+)@th105@@(Y\w+?)PA[UV]%s@1@@Z$' % re.escape(view), v)
        om = re.match(r'\?(\w+)@th105@@(Y\w+?)PAV(?:Character@1|AnimationObject@)@@Z$', o)
        if vm and om:
            free_renames[vm.group(1)] = om.group(1)
            free_symbols[v] = o
            # The view read a byte result where the function returns int.
            if vm.group(2)[2:3] == 'E' and om.group(2)[2:3] == 'H':
                narrow_calls.add(om.group(1))
    renames.update({k: v for k, v in free_renames.items() if k != v})

    for name, target in list(renames.items()):
        for fn, s, e in bodies:
            for local in {name, target.split('.')[0]}:
                if re.search(r'\b(?:int|unsigned|short|float|double|char|bool|auto)\s+(?:const\s+)?%s\b' % re.escape(local),
                             text[s:e]):
                    problems.append(f'{fn} declares a local {local} (renaming {name} to {target})')

    hard = [p for p in problems if not p.startswith('note:')]
    for p in problems:
        print(p)
    print('renames:', renames, peer_renames, free_calls)
    if hard:
        print('stopped: unresolved names')
        return 1
    if dry:
        return 0

    # Rewrite bodies from last to first.
    for fn, s, e in sorted(bodies, key=lambda b: -b[1]):
        chunk = text[s:e]
        head, brace, body = chunk.partition('{')
        body = apply_accessors(body)
        body = apply_base_calls(body)
        for old, new in renames.items():
            body = re.sub(r'(?<!->)(?<!::)(?<![\w.])(?:this->)?%s\b' % re.escape(old), new, body)
        for old in qualifier_drops:
            body = re.sub(r'(?<!->)(?<!::)(?<![\w.])%s\s*\.\s*' % re.escape(old), '', body)
        body = fix_spawn_args(body)
        for name in byte_args:
            body = re.sub(r'((?:(?<!>)\(|,)\s*)(%s)(\s*[,)])' % re.escape(name),
                          r'\1static_cast<unsigned char>(\2)\3', body)
        for fn_name in narrow_calls:
            body = wrap_byte_calls(body, fn_name)
        for old, call in free_calls.items():
            body = re.sub(r'(?<!->)(?<!::)(?<![\w.])%s\s*\((\s*\))?' % re.escape(old),
                         lambda m, call=call: f'{call}(this)' if m.group(1) else f'{call}(this, ', body)
        local_calls, local_renames = [], {}
        by_type = {}
        for ptype, qualified, pointer in peer_locals:
            by_type.setdefault(ptype, []).append((qualified, pointer))

        def retype(lm):
            choices = by_type[lm.group(1)]
            init = (lm.group(4) or '').strip()
            match = next(((q, p) for q, p in choices if p == init), None)
            if match is None and init:
                # Another path to a pointer member: use its declared class.
                last = re.split(r'->|\.', init)[-1]
                pointee = declared_pointee(last, header_text)
                if pointee == 'FighterType' and owner.endswith('Object'):
                    pointee = owner[:-len('Object')]
                q = (f'::{pointee}' if pointee in ROSTER else
                     pointee if pointee in ('AttackObject', 'AnimationObject', 'AnimationObjectBase')
                     else f'th105::{pointee}') if pointee else None
                match = next(((cq, cp) for cq, cp in choices if cq == q), (q, None) if q else None)
            qualified, pointer = match or choices[0]
            local_renames[lm.group(3)] = peer_renames.get(pointer, {})
            local_calls.extend((lm.group(3), m, c) for p, m, c in peer_calls if p == pointer)
            return qualified + lm.group(2) + lm.group(3)
        if by_type:
            body = re.sub(r'\b(%s)(\s*\*\s*(?:const\s+)?)(\w+)(?=\s*(?:=\s*([\w.>-]+?)\s*)?[=;])'
                          % '|'.join(map(re.escape, by_type)), retype, body)
        for pointer, method, call in peer_calls + local_calls:
            body = re.sub(r'(?<![\w.>])%s\s*->\s*%s\s*\(\s*\)' % (re.escape(pointer), method), f'{call}({pointer})', body)
            body = re.sub(r'(?<![\w.>])%s\s*->\s*%s\s*\(' % (re.escape(pointer), method), f'{call}({pointer}, ', body)
        for pointer, pmap in list(peer_renames.items()) + list(local_renames.items()):
            for old, new in pmap.items():
                body = re.sub(r'(%s\s*->\s*)%s\b' % (re.escape(pointer), re.escape(old)), r'\g<1>' + new, body)
        head = head.replace(f'{view}::', f'{owner}::')
        if fn in owner_names:
            head = re.sub(r'%s::%s\b' % (owner, fn), f'{owner}::{owner_names[fn]}', head)
        elif re.fullmatch(r'\w+', renames.get(fn, '')):
            head = re.sub(r'%s::%s\b' % (owner, fn), f'{owner}::{renames[fn]}', head)
        chunk = head + brace + body
        if owner in GLOBAL_OWNERS:
            chunk = '} // namespace th105\n\n' + chunk + '\n\nnamespace th105 {'
        text = text[:s] + chunk + text[e:]
    # Macros written for the view's bodies get the same renames.
    def rename_macro(m):
        line = apply_base_calls(apply_accessors(m.group(0)))
        for old in qualifier_drops:
            line = re.sub(r'(?<!->)(?<!::)(?<![\w.])%s\s*\.\s*' % re.escape(old), '', line)
        for old, new in renames.items():
            line = re.sub(r'(?<!->)(?<!::)(?<![\w.])%s\b' % re.escape(old), new, line)
        for old, call in free_calls.items():
            line = re.sub(r'(?<!->)(?<!::)(?<![\w.])%s\s*\((\s*\))?' % re.escape(old),
                          lambda m, call=call: f'{call}(this)' if m.group(1) else f'{call}(this, ', line)
        for name in byte_args:
            line = re.sub(r'((?:(?<!>)\(|,)\s*)(%s)(\s*[,)])' % re.escape(name),
                          r'\1static_cast<unsigned char>(\2)\3', line)
        for pointer, method, call in peer_calls:
            line = re.sub(r'(?<![\w.>])%s\s*->\s*%s\s*\(\s*\)' % (re.escape(pointer), method), f'{call}({pointer})', line)
            line = re.sub(r'(?<![\w.>])%s\s*->\s*%s\s*\(' % (re.escape(pointer), method), f'{call}({pointer}, ', line)
        for pointer, pmap in peer_renames.items():
            for old, new in pmap.items():
                line = re.sub(r'(%s\s*->\s*)%s\b' % (re.escape(pointer), re.escape(old)), r'\g<1>' + new, line)
        return fix_spawn_args(line)
    text = re.sub(r'^#define (?:[^\n]*\\\n)*[^\n]*', rename_macro, text, flags=re.M)
    for name in base4_macros:
        if len(re.findall(r'\b%s\b' % name, text)) == 1:
            text = re.sub(r'^#define %s\b[^\n]*\n' % name, '', text, flags=re.M)
    def drop_check_macros(t):
        for mm in list(re.finditer(r'^#define (\w+)\(([^)]*)\)(?:[^\n]*\\\n)*[^\n]*', t, re.M)):
            if 'offsetof(' in mm.group(0) and (re.search(r'\b%s\b' % re.escape(view), mm.group(0)) or
                                               re.search(r'^%s\(\s*%s\b' % (re.escape(mm.group(1)), re.escape(view)), t, re.M)):
                t = t.replace(mm.group(0) + '\n', '')
                t = re.sub(r'^%s\([^\n]*\);?\n' % re.escape(mm.group(1)), '', t, flags=re.M)
                t = re.sub(r'^#undef %s\n' % re.escape(mm.group(1)), '', t, flags=re.M)
        return t
    for old_name in free_renames:
        pattern = r'^[^\n;{}]*\b%s\s*\([^;{}]*\);\n' % re.escape(old_name)
        text = re.sub(pattern, '', text, flags=re.M)
        if htext is not None:
            htext = re.sub(pattern, '', htext, flags=re.M)
    if htext is not None:
        htext = re.sub(r'^(?:class|struct) %s;\n' % re.escape(view), '', htext, flags=re.M)
    text = drop_check_macros(text)
    if htext is not None:
        htext = drop_check_macros(htext)
    elif sibling.exists():
        sibling.write_text(drop_check_macros(sibling.read_text()))
    # Delete the class and the offset checks that name it.
    if htext is None:
        span = class_span(text, view)
        text = text[:span[0]] + text[span[1]:]
    else:
        hspan = class_span(htext, view)
        htext = htext[:hspan[0]] + htext[hspan[1]:]
        htext = re.sub(r'^\s*//[^\n]*\n(?=\s*(?:int|void|float|unsigned|\}|class|struct))', '', htext, count=1, flags=re.M)
        htext = re.sub(r'typedef char \w+\s*\[[^;]*?\b%s\b[^;]*?\];\n?' % re.escape(view), '', htext, flags=re.S)
        if re.search(r'\b%s\s*\*' % re.escape(view), htext):
            htext = re.sub(r'\b%s(\s*\*)' % re.escape(view),
                           (f'::{owner}' if owner.endswith('Object') and owner in ROSTER else 'Character') + r'\1',
                           htext)
            htext = htext.replace('namespace th105 {\n', 'namespace th105 {\nclass Character;\n', 1)
        header.write_text(htext)
    text = re.sub(r'typedef char \w+\s*\[[^;]*?\b%s\b[^;]*?\];\n?' % re.escape(view), '', text, flags=re.S)
    text = re.sub(r'^(?:class|struct) %s;\n' % re.escape(view), '', text, flags=re.M)
    pointer_type = f'::{owner}' if owner.endswith('Object') and owner in ROSTER else 'Character'
    text = re.sub(r'\b%s(\s*\*)' % re.escape(view), pointer_type + r'\1', text)
    # Forward declarations of the view go; the owner is declared already.
    text = re.sub(r'^[ \t]*(?:class|struct)\s+%s\s*;[ \t]*\n' % re.escape(view), '', text, flags=re.M)
    text = re.sub(r'\b%s\b' % re.escape(view), owner, text)
    text = re.sub(r'namespace th105 \{\s*\} // namespace th105\n*', '', text)
    # Peer views the folded bodies no longer name.
    for ptype in {p for p, _ in re.findall(r'^\s*(\w+View)\s*\*\s*(\w+);', decl, re.M)} - {view}:
        files = [(source, text)] + ([(header, header.read_text())] if header.exists() else [])
        uses = sum(len(re.findall(r'\b%s\b' % ptype, t)) for _, t in files)
        own = sum(len(re.findall(r'(?:struct|class) %s\b|\[[^;]*\b%s\b[^;]*\];' % (ptype, ptype), t, re.S)) for _, t in files)
        if uses == own:
            for path, t in files:
                t = re.sub(r'(?:struct|class) %s \{[^}]*\};\n*' % ptype, '', t)
                t = re.sub(r'typedef char \w+\s*\[[^;]*?\b%s\b[^;]*?\];\n?' % ptype, '', t, flags=re.S)
                if path == source:
                    text = t
                else:
                    path.write_text(t)
    includes = list(re.finditer(r'^#include [^\n]+\n', text, re.M))
    at = includes[-1].end() if includes else 0
    roster_header = ('characters/RosterObjectPools.hpp' if owner.endswith('Object')
                     else 'characters/RosterFighters.hpp')
    for needed in ([roster_header, 'characters/RosterFighters.hpp'] if owner.endswith('Object')
                   else [roster_header]):
        if owner in ROSTER and needed not in text:
            text = text[:at] + f'#include "{needed}"\n' + text[at:]
            at = text.index('\n', at) + 1
    if owner in EFFECT_OWNERS and EFFECT_HEADER not in text:
        text = text[:at] + f'#include "{EFFECT_HEADER}"\n' + text[at:]
        at = text.index('\n', at) + 1
    if owner in GLOBAL_OWNERS and 'using namespace th105;' not in text:
        text = text[:at] + '\nusing namespace th105;\n\n' + text[at:]
    elif 'characters/Character' not in text and 'RosterFighters' not in text:
        text = text[:at] + '#include "characters/CharacterEx.hpp"\n\n' + text[at:]
    text = re.sub(r'\n{3,}', '\n\n', text).rstrip('\n') + '\n'
    source.write_text(text)

    # Declare the moved helpers on the owner class.
    oh = owner_header(owner)
    otext = oh.read_text()
    ospan = class_span(otext, owner)
    owner_body = otext[ospan[0]:ospan[1]] if ospan else ''
    additions = []
    for name in sorted(defined):
        final = owner_names.get(name, name)
        if re.search(r'\b%s\s*\(' % re.escape(final), owner_body):
            continue
        for dm in re.finditer(r'^[ \t]*(?:(?:public|private|protected)\s*:\s*)?((?:(?!//)[^;{}\n:])*?\b%s\s*\([^;{}]*\)\s*(?:const)?)\s*;'
                              % re.escape(name), decl, re.M | re.S):
            line = re.sub(r'\s+', ' ', dm.group(1)).strip()
            line = re.sub(r'\b%s(\s*\*)' % re.escape(view), r'Character\1', line)
            line = re.sub(r'^(?:virtual|static)\s+', '', line)
            if owner in ROSTER:
                line = re.sub(r'\b(Character|CharacterEx|FighterSequenceSlot|AttackCandidate)\b', r'th105::\1', line)
                line = line.replace('th105::th105::', 'th105::')
            if f'    {line};' not in additions:
                additions.append(f'    {line};')
    known = {'th105', 'Character', 'CharacterEx', 'FighterSequenceSlot', 'AttackCandidate', 'void', 'int',
             'char', 'short', 'float', 'double', 'unsigned', 'signed', 'const', 'bool', 'long'}
    forwards = []
    for k, line in enumerate(additions):
        for t in set(re.findall(r'\b(\w+)\s*[*&]', line)) - known:
            km = re.search(r'^\s*(struct|class)\s+%s\b' % re.escape(t), text + (sibling.read_text() if sibling.exists() else ''), re.M)
            if km and owner in ROSTER:
                forwards.append(f'{km.group(1)} {t};')
                line = re.sub(r'(?<!::)\b%s\b' % re.escape(t), f'th105::{t}', line)
        additions[k] = line
    if forwards and owner in ROSTER:
        first = otext.index('\n//') if '\n//' in otext else otext.index('\nclass')
        block = '\nnamespace th105 {\n' + '\n'.join(sorted(set(forwards))) + '\n}\n'
        otext = otext[:first] + block + otext[first:]
        ospan = class_span(otext, owner)
    if additions and ospan:
        close = otext.rindex('};', ospan[0], ospan[1])
        otext = otext[:close] + '\n'.join(additions) + '\n' + otext[close:]
        oh.write_text(otext)
        for a in additions:
            print('declared', a.strip())

    # Exact-unit keys and link bindings.
    manifest = ROOT / 'config/match-units.toml'
    mtext = manifest.read_text()
    rel = source.relative_to(ROOT).as_posix()
    blocks = re.split(r'(?=^\[units\.)', mtext, flags=re.M)
    for i, block in enumerate(blocks):
        if f'source = "{rel}"' not in block:
            continue
        for name in defined:
            final = owner_names.get(name, name)
            block = re.sub(r'"\?%s@%s@th105@@\w+(?:@\w*)*Z' % (re.escape(name), re.escape(view)),
                           f'"{owner}_{final}', block)
            block = block.replace(f'"{view}_{name}"', f'"{owner}_{final}"')
            block = block.replace(f'symbol_base = "{name}"', f'symbol_base = "{owner}_{final}"')
        for v_sym, o_sym in list(free_symbols.items()) + list(free_symbols_base.items()):
            block = block.replace(f'"{v_sym}=', f'"{o_sym}=')
        # Calls through peer views now name the methods those views bind to.
        for v_sym, o_sym in aliases():
            pm = re.match(r'\?(\w+)@(%s)@th105@@' % '|'.join(map(re.escape, peer_types or {'-'})), v_sym)
            if pm:
                block = block.replace(f'"{v_sym}=', f'"{o_sym}=')
                block = block.replace(f'"{pm.group(2)}_{pm.group(1)}=', f'"{o_sym}=')
        block = re.sub(r'PA[UV]%s@' % re.escape(view), 'PAVCharacter@', block)
        for old_name, new_name in free_renames.items():
            block = block.replace(f'"?{old_name}@th105@@', f'"?{new_name}@th105@@')
            block = block.replace(f'"{old_name}=', f'"{new_name}=')
        for name, key in helper_keys.items():
            block = re.sub(r'"\?%s@%s@th105@@[^"=]*=' % (re.escape(name), re.escape(view)), f'"{key}=', block)
            block = block.replace(f'"{view}_{name}=', f'"{key}=')
            block = block.replace(f'"{name}=', f'"{key}=')
        blocks[i] = block
    manifest.write_text(''.join(blocks))
    drop = [v for v, o in aliases() if re.match(r'\?\w+@%s@th105@@' % re.escape(view), v)
            or re.search(r'PA[UV]%s@' % re.escape(view), v)
            or (re.match(r'\?(\w+)@%s@(?:th105@)?@' % owner, v)
                and re.match(r'\?\w+@%s@th105@@' % re.escape(view), o))]
    subprocess.run([sys.executable, str(ROOT / 'scripts/semantic/drop_aliases.py'), *drop], check=True)
    # Bindings whose owner was a method of the view now name the owner class.
    link = ROOT / 'scripts/probe-game-link.py'
    ltext = link.read_text()
    qualified = f'@{owner}@th105@@' if owner not in GLOBAL_OWNERS else f'@{owner}@@'
    for name in defined:
        final = owner_names.get(name, name)
        pattern = r"(\?)%s@%s@th105@@([\w@$]*)" % (re.escape(name), re.escape(view))
        if owner in GLOBAL_OWNERS:
            ltext = re.sub(pattern + r"(?=')", lambda m: m.group(1) + final + qualified + m.group(2)
                           if not re.search(r'@\d', m.group(2)) else m.group(0), ltext)
        else:
            ltext = re.sub(pattern, lambda m: m.group(1) + final + qualified + m.group(2), ltext)
    link.write_text(ltext)
    for name in sorted(defined):
        print(f'defined {owner}::{owner_names.get(name, name)}')
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
