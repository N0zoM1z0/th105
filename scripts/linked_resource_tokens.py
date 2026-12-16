"""Replay the real wave and texture callers of the shared resource-token pool."""
import hashlib
from pathlib import Path
import struct

import linked_pe as core
from linked_design_vtables import LOADER
from linked_lifecycle import cleanup_eh, private_entry, unique_symbol
from linked_logic_error_origins import require


def qualify(pe, game, functions, symbols, read, units):
    wave = units['exact-first-wave-service-load']
    csv = units['exact-first-csv-file-loading']
    text = units['gpt-web-text-texture-runtime']
    owner = 'main.ltcg.obj'
    wave_owner, text_owner = (Path(unit['object']).with_suffix('.ltcg.obj').name for unit in (wave, text))

    def spec(unit, address):
        entry, = (f for f in unit['functions'] if int(f['address'], 0) == address)
        return entry

    acquire = spec(wave, 0x405090)
    wave_load = spec(wave, 0x401AF0)
    texture_load = spec(csv, 0x404C90)
    texture_text = spec(text, 0x404D00)

    def call_symbol(entry, address):
        name, = (mapping.rsplit('=', 1)[0] for mapping in entry['rel32_targets']
                 if int(mapping.rsplit('=', 1)[1], 0) == address)
        return name

    release = call_symbol(wave_load, 0x405200)
    lock = call_symbol(acquire, 0x401870)
    texture_name = call_symbol(texture_load, 0x405090)
    src, dst = (p.OPTIONAL_HEADER.ImageBase for p in (pe, game))
    src_range, dst_range = (src, src + pe.OPTIONAL_HEADER.SizeOfImage), (dst, dst + game.OPTIONAL_HEADER.SizeOfImage)
    exports = {e.name.decode(): src + e.address for e in pe.DIRECTORY_ENTRY_EXPORT.symbols}
    start = private_entry(functions, exports, acquire['symbol_base'], wave_owner)
    texture_start, texture_module = symbols[texture_name][0]
    require(len(symbols[texture_name]) == 1 and texture_start not in exports.values()
            and texture_name == call_symbol(texture_text, 0x405090), 'texture acquisition is not one private provider')
    texture_owner = texture_module.split()[-1]
    bindings = [b for unit in (wave, csv, text) for b in core.target_bindings(unit)]
    buffer_owner = Path(units['exact-first-bgm-stream-lifetime']['object']).with_suffix('.ltcg.obj').name
    types = core.source_vtables(pe, symbols, functions, core.target_vtables(wave), buffer_owner)
    cookie = unique_symbol(symbols, '___security_cookie', 'libcmt:gs_cookie.obj')
    require(core.pe_data(pe, cookie, 4) == read(0x6F7A88, 4), 'resource-token cookie differs')
    cookie_ref = dict(kind='runtime', symbol='___security_cookie', source_address=cookie, address=0x6F7A88, size=4)
    imports = {e.address: (d.dll.decode().lower(), core.import_identity(e))
               for d in pe.DIRECTORY_ENTRY_IMPORT for e in d.imports}

    # Resolve calls by their actual named linker definition, then compare the
    # complete stream including all intra-function branches and relocations.
    def replay(entry, module, address, size, padding=0):
        symbol = entry['symbol_base']
        va = unique_symbol(symbols, symbol, module)
        raw, target = core.linked_body(pe, functions, va), read(address, size)
        require(len(raw) == size, f'resource-token extent differs at {address:#x}')
        core.decode_closed_body(target, address)
        calls = {n: int(a, 0) for n, a in (v.split('=') for v in entry.get('rel32_targets', []))}

        def resolve(at):
            return core.resolve_linked_call(at, pe, functions, imports, calls, {})

        refs, eh = [], []
        if 'eh_cleanup' in entry:
            refs, eh = cleanup_eh(entry, pe, game, functions, exports, module, va, raw, target,
                                  [cookie_ref], bindings, types, resolve, dst_range, read)
        body, rel32, absolute = core.canonicalize(raw, va, address, bindings, resolve,
                                                  src_range, dst_range, types, internal_refs=refs)
        require(body == target, f'complete resource-token body differs at {address:#x}: {symbol}')
        require(pe.get_data(va + size - src, padding) == read(address + size, padding) == b'\xcc' * padding,
                f'resource-token trap padding differs at {address + size:#x}')
        core.validate_body_relocations(pe, va, size + padding, absolute)
        return dict(address=address, source_address=va, symbol=symbol, owner=module, size=size, padding=padding,
                    sha256=hashlib.sha256(body).hexdigest(), rel32=rel32, absolute=absolute, eh=eh)

    bodies = [replay(acquire, wave_owner, 0x405090, 364, 4),
              replay(wave_load, wave_owner, 0x401AF0, 224),
              replay(texture_load, owner, 0x404C90, 99),
              replay(texture_text, text_owner, 0x404D00, 111),
              replay(dict(symbol_base=lock), owner, 0x401870, 13, 3)]
    bodies.append(replay(dict(symbol_base=release, rel32_targets=[
        '__invalid_parameter_noinfo=0x0068A143',
        '?_Buynode@?$list@IV?$allocator@I@std@@@std@@IAEPAU_Node@?$_List_nod@IV?$allocator@I@std@@@2@PAU342@0ABI@Z=0x004129E0',
        '?_Incsize@?$list@IV?$allocator@I@std@@@std@@IAEXI@Z=0x00402700',
    ]), wave_owner, 0x405200, 167))
    texture_acquire = {**acquire, 'symbol_base': texture_name, 'rel32_targets': [
        mapping.replace('VCDSBuffer@@', 'UIDirect3DTexture9@@')
        for mapping in acquire['rel32_targets']
    ]}
    bodies.append(replay(texture_acquire, texture_owner, 0x405090, 364, 4))
    caller_sites = ((bodies[1]['source_address'] + 0x1e, 0x401B0E, start),
                    (bodies[2]['source_address'] + 0x13, 0x404CA3, texture_start),
                    (bodies[3]['source_address'] + 0x12, 0x404D12, texture_start),
                    (unique_symbol(symbols, LOADER, owner) + 0x190, 0x40B190, texture_start))
    for source_site, target_site, caller_target in caller_sites:
        for at, code, callee in ((source_site, pe.get_data(source_site - src, 5), caller_target),
                                 (target_site, read(target_site, 5), 0x405090)):
            require(code[:1] == b'\xe8' and at + 5 + struct.unpack_from('<i', code, 1)[0] == callee,
                    f'caller at {at:#x} does not reach the shared resource-token acquisition')
        core.validate_body_relocations(pe, source_site, 5, [])
    return dict(bodies=bodies, acquisition_calls=[dict(source=s, target=t) for s, t, _ in caller_sites])
