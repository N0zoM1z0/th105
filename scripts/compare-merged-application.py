#!/usr/bin/env python3
"""Replay the real application singleton and its thread island in the merged CSV PE."""
import argparse
import hashlib
import json
from pathlib import Path

import pefile

import linked_pe as core
from linked_lifecycle import (cleanup_eh, int_catch_eh, layout_inputs, object_witnesses,
                              unique_symbol)
from linked_logic_error_origins import require
from linked_noreturn import instructions
from workflow_manifest import load_manifest

INITIALIZATION = 'exact-first-application-initialization'
SCENE = 'cross-v106a-application-scene-lifecycle'
GRAPHICS = 'cross-v106a-application-graphics-worker'
LISTENERS = 'gpt-web-audio-scheduler-listeners'
THREAD_ENTRIES = 'cross-v106a-application-thread-entries'
BOOTSTRAP = '?initialize@ApplicationState@th105@@QAE_NPBUApplicationStartupOptions@2@@Z'
CONTROL = '_application_control_worker'


def native_layout(unit):
    configured = core.ROOT / unit['object']
    local = core.ROOT / 'build/csv-range-merged/inputs' / configured.name
    for image in (configured, local):
        try:
            witness, = layout_inputs(unit, image)
            provenance = json.loads(image.with_suffix('.link.json').read_text())
        except FileNotFoundError:
            continue
        if [witness] == provenance.get('layout_inputs'):
            return witness['layout']
    raise ValueError('build the merged application singleton to attest its native COFF layout')


def qualify(image, units, c):
    game, pe = pefile.PE(str(c.TARGET)), pefile.PE(str(image))
    maps = image.with_suffix('.map').read_text()
    functions, symbols = core.parse_map(maps), core.parse_map_symbols(maps)
    sr, tr = [(p.OPTIONAL_HEADER.ImageBase, p.OPTIONAL_HEADER.ImageBase + p.OPTIONAL_HEADER.SizeOfImage)
              for p in (pe, game)]
    exports = {e.name.decode(): sr[0] + e.address for e in pe.DIRECTORY_ENTRY_EXPORT.symbols}
    imports = {e.address: (d.dll.decode().lower(), core.import_identity(e))
               for d in pe.DIRECTORY_ENTRY_IMPORT for e in d.imports}
    read = c.target_bytes
    init, scene, graphics, listeners = [units[n] for n in (INITIALIZATION, SCENE, GRAPHICS, LISTENERS)]

    def owner(unit, suffix='.ltcg.obj'):
        return Path(unit['object']).with_suffix(suffix).name

    init_owner, scene_owner, graphics_owner = map(owner, (init, scene, graphics))
    callback_owner = owner(scene, '.cil2.obj')
    ctor, = init['functions']
    state, = init['link_objects']
    layout = native_layout(init)
    tables = core.source_vtables(pe, symbols, functions, core.target_vtables(init),
                                owner(units['exact-first-bgm-stream-lifetime']))
    init_bind = core.target_bindings(init)
    # This merge links the pinned Vorbis SDK and its standard I/O initializer.
    app_refs, lifecycle = object_witnesses(dict(init, link_xiph_sdk=True), pe, game, functions,
        symbols, exports, init_owner, c.known_data_targets(), read,
        layout_alignments={state['symbol']: layout['alignment']}, bindings=init_bind,
        vtables=tables, imports=imports)
    bodies = []

    def replay(f, module, size, bind, refs=(), vtables=()):
        address, name = int(f['address'], 0), f['symbol_base']
        start = unique_symbol(symbols, name, module)
        raw, native = core.linked_body(pe, functions, start), read(address, size)
        targets = {n: int(a, 0) for n, a in (v.split('=') for v in f.get('rel32_targets', []))}

        def resolve(destination):
            return core.resolve_linked_call(destination, pe, functions, imports, targets, {})

        eh, entries = [], ()
        if 'eh_cleanup' in f:
            refs, eh = cleanup_eh(f, pe, game, functions, exports, module, start, raw, native,
                                  refs, bind, vtables, resolve, tr, read)
        if 'eh_int_catch' in f:
            raw, entries, refs, eh = int_catch_eh(f, pe, game, functions, symbols, exports, module,
                start, raw, native, refs, bind, resolve, tr, read)
        alignment = {int(site, 0) - address for site in f.get('alignment_sites', [])}
        if alignment:
            core.decode_closed_body(native, address, alignment_sites={address + off for off in alignment})
        body, calls, absolute = core.canonicalize(raw, start, address, bind, resolve, sr, tr, vtables,
            internal_refs=refs, extra_entries=entries, alignment_sites={start + off for off in alignment})
        require(body == native, f'complete application body differs at {address:#x}')
        pad = -(address + size) % 16
        if read(address + size, pad) == b'\xcc' * pad:
            require(pe.get_data(start + size - sr[0], pad) == b'\xcc' * pad,
                    f'application trap padding differs at {address + size:#x}')
        else:
            pad = 0
        core.validate_body_relocations(pe, start, size + pad, absolute)
        bodies.append(dict(address=address, source_address=start, symbol=name, owner=module,
            size=size, sha256=hashlib.sha256(body).hexdigest(), padding=pad,
            rel32=calls, absolute=absolute, eh=eh))

    replay(ctor, init_owner, 255, init_bind, app_refs, tables)
    wait, = [f for f in units['gpt-web-battle-thread-handle-runtime']['functions'] if f['address'] == '0x00414640']
    replay(wait, init_owner, 73, init_bind)
    scene_bind = [b for b in core.target_bindings(scene) if b['symbol'] != state['symbol']]
    for f, size in zip(scene['functions'], (148, 53, 281), strict=True):
        replay(f, scene_owner, size, scene_bind, app_refs)
    for f, size in zip(units[THREAD_ENTRIES]['functions'], (28, 28, 48), strict=True):
        replay(f, callback_owner, size, scene_bind, app_refs)
    gfx_bind = core.target_bindings(graphics)
    runtime_refs, _ = object_witnesses(graphics, pe, game, functions, symbols, exports,
        graphics_owner, c.known_data_targets(), read, bindings=gfx_bind, imports=imports)
    worker, = graphics['functions']
    replay(worker, graphics_owner, 401, gfx_bind, runtime_refs)
    presenter, = [f for f in units['cross-v106a-render-primitives']['functions'] if f['address'] == '0x00401060']
    replay(presenter, owner(graphics, '.coff0.obj'), 81, gfx_bind, runtime_refs)
    for f, size in zip(listeners['functions'], (169, 193, 184), strict=True):
        replay(f, owner(listeners), size, core.target_bindings(listeners))

    by_address = {b['address']: b for b in bodies}
    boot = unique_symbol(symbols, BOOTSTRAP, owner(units['exact-first-application-bootstrap-linked']))
    boot_code = core.linked_body(pe, functions, boot)
    thread_import = unique_symbol(symbols, '__imp__CreateThread@24', '<absolute>')
    native_import = [(dll.dll.lower(), entry.name) for dll in game.DIRECTORY_ENTRY_IMPORT
                     for entry in dll.imports if entry.address == thread_import]
    require(native_import == [(b'kernel32.dll', b'CreateThread')]
            and boot_code[0x89:0x8f] == read(0x407e29, 6) == b'\x8b\x3d' + thread_import.to_bytes(4, 'little'),
            'bootstrap does not load the native CreateThread import')
    core.validate_body_relocations(pe, boot + 0x89, 6, [])
    threads = []
    for offset, address in ((0xbe, 0x408820), (0x196, 0x408870), (0x1c0, 0x408800)):
        source = by_address[address]['source_address']
        tail = b'\x6a\x00\x6a\x00\xff\xd7'  # two zero arguments, call edi
        require(boot_code[offset:offset+11] == b'\x68' + source.to_bytes(4, 'little') + tail
                and read(0x407da0 + offset, 11) == b'\x68' + address.to_bytes(4, 'little') + tail,
                f'bootstrap passes the wrong real callback at offset {offset:#x}')
        core.validate_body_relocations(pe, boot + offset, 11, [{'field_offset': 1}])
        threads.append(dict(site=0x407da0 + offset, target=address))

    worker = unique_symbol(symbols, CONTROL, callback_owner)
    head = core.linked_body(pe, functions, worker)
    catch = worker + len(head)
    require(any(n.startswith('__catch$' + CONTROL + '$') for n, _ in functions[catch]),
            'merged control worker has no adjacent catch')
    complete = head + core.linked_body(pe, functions, catch)
    src_calls = instructions(complete, worker)
    dst_calls = instructions(read(0x4081e0, 771), 0x4081e0)
    control = dict(source_address=worker, source_size=len(complete), catch_offset=len(head), exact_callees=[])
    for address, count in ((0x408080, 1), (0x401060, 1), (0x414640, 1),
                           (0x419350, 1), (0x419400, 1), (0x4194d0, 2)):
        source = by_address[address]['source_address']
        src = [i.address for i in src_calls if i.bytes[0] == 0xe8 and i.operands[0].imm == source]
        dst = [i.address for i in dst_calls if i.bytes[0] == 0xe8 and i.operands[0].imm == address]
        require(len(src) == len(dst) == count, f'control worker loses its real callee at {address:#x}')
        for site in src:
            core.validate_body_relocations(pe, site, 5, [])
        control['exact_callees'].append(dict(target=address, source_sites=src, target_sites=dst))
    return dict(lifecycle=lifecycle, layout=layout, bodies=bodies, bootstrap_callbacks=threads,
                nonexact_control=control)


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('image', type=Path, nargs='?', default=core.ROOT / 'build/csv-range-merged/merged.dll')
    image = cli.parse_args().image
    c = core.comparator()
    pin = c.verify_target()
    report = qualify(image, load_manifest()['units'], c)
    print(json.dumps(dict(target_sha256=pin, image_sha256=core.sha(image),
                          map_sha256=core.sha(image.with_suffix('.map')), **report), indent=2))


if __name__ == '__main__':
    main()
