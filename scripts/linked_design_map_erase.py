"""Keep the native Scenario destructor's Design erase chain in the loader link."""
import csv
import json
import os
from pathlib import Path
import struct
import subprocess

import linked_pe as core
from linked_bad_alloc_origins import throw_witness
from linked_lifecycle import cleanup_eh, unique_symbol
from linked_logic_error_origins import digest, require
from linked_network_tree_erase_origins import LITERAL, OUT_VTABLE, STRING_DTOR, TEXT, THROW_INFO, throw_metadata
from workflow_manifest import load_manifest

SCENARIO = '??1ScenarioResultResource@th105@@QAE@XZ'
EH = {0x454BF0: (0x6BA816, 0x6E0384), 0x421890: (0x6B711E, 0x6DD414),
      0x420D90: (0x6B8C38, 0x6DEC74)}


def retain(image, unit):
    """Relink the already attested CSV inputs, retaining a real COFF consumer."""
    out = core.ROOT / 'build/design-map-erase' / image.name
    out.parent.mkdir(parents=True, exist_ok=True)
    metadata = json.loads(image.with_suffix('.link.json').read_text())

    def win(path):
        return 'Z:' + str(path.resolve()).replace('/', '\\')

    args = [('/OUT:' + win(out)) if x.startswith('/OUT:') else
            ('/MAP:' + win(out.with_suffix('.map'))) if x.startswith('/MAP:') else x
            for x in metadata['link_command']]
    args.append('/INCLUDE:' + SCENARIO)
    env = os.environ.copy()
    for key in ('CL', '_CL_', 'LINK', '_LINK_', 'INCLUDE', 'LIB', 'LIBPATH'):
        env.pop(key, None)
    env.update(WINEPREFIX=env.get('TH105_WINEPREFIX', str(core.ROOT / '.tools/wine-msvc8')),
               WINEARCH='win32', WINEDEBUG='-all')
    log = out.with_suffix('.link.log')
    with log.open('w') as stream:
        result = subprocess.run(args, cwd=core.ROOT, env=env, stdout=stream,
                                stderr=subprocess.STDOUT, timeout=45)
    core.check_build_phase('link', result.returncode, log)
    # Keep this distinct from the configured build. All object files remain the
    # same named inputs; a fresh sidecar records the different link and its outputs.
    inputs = [image.with_suffix('.ltcg.obj').name, image.with_suffix('.bindings.obj').name]
    inputs += [x['object'] for x in metadata['coff_inputs'] + metadata['cil_inputs']]
    for name in inputs:
        path = out.with_name(name)
        if path.is_symlink():
            path.unlink()
        path.symlink_to(image.with_name(name))
    sdk = out.with_suffix('.png-sdk')
    if sdk.is_symlink():
        sdk.unlink()
    sdk.symlink_to(image.with_suffix('.png-sdk'), target_is_directory=True)
    from linked_png_sdk import inputs as png_inputs
    metadata.update(link_command=args, image_sha256=core.sha(out),
                    map_sha256=core.sha(out.with_suffix('.map')), png_archives=png_inputs(unit, out))
    out.with_suffix('.link.json').write_text(json.dumps(metadata, indent=2) + '\n')
    return out


def replay_range(body, start, native, roles):
    """The checked range erase has a single unreachable NOP before its loop."""
    from giant_owner_audit import reachable_boundary_audit

    at = 0x421050
    audit = reachable_boundary_audit(body, start, {})
    require(audit['unreached_ranges'] == [[start + 0x7F, start + 0x80]]
            and not audit['unresolved_indirect_exits'] and not audit['internal_call_targets']
            and (start + 0x80) % 16 == 0 and body[0x7F] == native[0x7F] == 0x90,
            'Design range erase loop alignment or CFG differs')
    canonical, calls = bytearray(body), []
    for edge in audit['direct_external_targets']:
        name, target = roles[edge['address']]
        for site in edge['sites']:
            off = site['address'] - start
            require(site['kind'] == 'call' and body[off] == 0xE8,
                    'Design range erase has an unexpected external edge')
            struct.pack_into('<i', canonical, off + 1, target - (at + off + 5))
            calls.append(dict(offset=off + 1, symbol=name, target=target))
    require(len(calls) == 6, 'Design range erase call count differs')
    return bytes(canonical), sorted(calls, key=lambda r: r['offset'])


def qualify(pe, game, maps, owner, read, binding_unit):
    functions, symbols = core.parse_map(maps), core.parse_map_symbols(maps)
    exports = {e.name.decode(): core.IMAGE_BASE + e.address for e in pe.DIRECTORY_ENTRY_EXPORT.symbols}
    providers = load_manifest()['units']
    roots = [f for f in providers['cross-v106a-design-base-lifetime']['functions']
             if f['address'] not in ('0x004217F0', '0x00421930')]
    roots += providers['cross-v106a-scenario-result-lifetime']['functions']
    with (core.ROOT / 'config/functions.csv').open(newline='') as stream:
        sizes = {int(r['address'], 0): int(r['size']) for r in csv.DictReader(stream)}
    linked_image = Path(binding_unit['object'])
    coff = linked_image.with_suffix('.coff3.obj').name
    require(binding_unit['linked_coff_sources'][3] == 'src/battle/scenario/ScenarioResultLifetime.cpp',
            'wrong ScenarioResultResource destructor provider')
    cils = {0x40C770, 0x40C7C0, 0x40CC30}
    roles = {}

    def bind(name, address, module):
        va = unique_symbol(symbols, name, module)
        require(va not in roles, 'ambiguous Design erase source role: ' + name)
        roles[va] = (name, address)
        return va

    entries = {}
    for f in roots:
        address = int(f['address'], 0)
        name = f['symbol_base']
        module = owner if address in cils else coff
        va = bind(name, address, module)
        require(va not in exports.values(), 'Design erase must survive through an unexported consumer')
        entries[address] = (name, va, module)

    for name, address, module in (
        ('??3@YAXPAX@Z', 0x6898EA, 'libcmt:delete.obj'),
        ('__invalid_parameter_noinfo', 0x68A143, 'libcmt:invarg.obj'),
        ('__CxxThrowException@8', 0x68A153, 'libcmt:throw.obj'),
        ('@__security_check_cookie@4', 0x689D25, 'libcmt:secchk.obj'),
        ('___CxxFrameHandler3', 0x6899E7, 'libcmt:trnsctrl.obj'),
        ('??1IColor@@UAE@XZ', 0x40AD50, owner),
        ('??1CTile@@UAE@XZ', 0x40AD50, owner),
        ('?_Tidy@?$list@PAVCDesignObjectBase@@V?$allocator@PAVCDesignObjectBase@@@std@@@std@@IAEXXZ', 0x435EB0, coff),
        ('??1?$list@PAVCDesignObjectBase@@V?$allocator@PAVCDesignObjectBase@@@std@@@std@@QAE@XZ', 0x46B1F0, coff),
        ('??1?$vector@UDesignTextureHandle@th105@@V?$allocator@UDesignTextureHandle@th105@@@std@@@std@@QAE@XZ', 0x435F90, coff),
    ):
        bind(name, address, module)
    bind(next(s for s in symbols if s.startswith('?release_title_resource_handle@TitleResourceManager@th105@@QAE_NUDesignTextureHandle@')), 0x404D70, owner)
    for spec in next(f for f in roots if f['address'] == '0x00420D90')['rel32_targets']:
        name, address = spec.split('='); address = int(address, 0)
        if address in (0x4021C0, 0x401670):
            bind(name, address, owner)
    bind(STRING_DTOR, 0x401E00, owner)

    def source(va, size):
        return pe.get_data(va - core.IMAGE_BASE, size)

    cookie = unique_symbol(symbols, '___security_cookie', 'libcmt:gs_cookie.obj')
    require(source(cookie, 4) == read(0x6F7A88, 4), 'Design erase security cookie differs')
    literal = unique_symbol(symbols, LITERAL, owner)
    require(core.readonly_data(pe, literal, len(TEXT)) == read(0x6D69B4, len(TEXT)) == TEXT,
            'Design erase invalid-iterator literal differs')
    throw_info, metadata = throw_metadata(pe, game, symbols, owner, read)
    tables = []
    for name, module, target, type_name in (
        ('??_7IColor@@6B@', linked_image.with_suffix('.coff1.obj').name, 0x6C0624, '.?AUIColor@@'),
        (OUT_VTABLE, linked_image.with_suffix('.coff0.obj').name, 0x6C05DC, '.?AVout_of_range@std@@'),
    ):
        va = unique_symbol(symbols, name, module)
        require(core.primary_type_name(pe, va) == core.primary_type_name(game, target) == type_name,
                'Design erase vtable type differs: ' + name)
        tables.append(dict(source_address=va, target_address=target, symbol=name, target_key=type_name))
    in_range = lambda p: (p.OPTIONAL_HEADER.ImageBase,
                          p.OPTIONAL_HEADER.ImageBase + p.OPTIONAL_HEADER.SizeOfImage)
    bind_data = core.target_bindings(binding_unit)
    infos = [dict(kind='runtime', symbol='___security_cookie', source_address=cookie, address=0x6F7A88, size=4),
             dict(kind='literal', symbol=LITERAL, source_address=literal, address=0x6D69B4,
                  size=len(TEXT), literal_size=len(TEXT), read_offset=0, allow_pointer_push=True),
             dict(kind='object', symbol=THROW_INFO, source_address=throw_info, address=0x6E3BA4, size=16)]
    body_reports, eh_reports = [], []
    for at, (name, va, module) in entries.items():
        body = core.linked_body(pe, functions, va)
        size = sizes[at]
        refs = infos
        if at in EH:
            handler, info = EH[at]
            spec = dict(symbol_base=name, address=f'{at:#x}', eh_cleanup=dict(handler=f'{handler:#x}', info=f'{info:#x}'))
            refs, report = cleanup_eh(spec, pe, game, functions, exports, module, va, body,
                 read(at, size), refs, bind_data, tables, roles.__getitem__, in_range(game), read)
            eh_reports.extend(report)
        if at == 0x421050:
            canonical, calls = replay_range(body, va, read(at, size), roles)
            absolute = []
        else:
            exits = {va + 0x17: unique_symbol(symbols, '__invalid_parameter_noinfo', 'libcmt:invarg.obj')} if at == 0x43B340 else {}
            canonical, calls, absolute = core.canonicalize(body, va, at, bind_data, roles.__getitem__,
                 in_range(pe), in_range(game), tables, internal_refs=refs, external_exits=exits)
        require(canonical == read(at, size), f'Design erase body differs at {at:#x}')
        pad = -(at + size) % 16
        require(source(va + size, pad) == read(at + size, pad) == b'\xcc' * pad,
                f'Design erase alignment differs at {at + size:#x}')
        core.validate_body_relocations(pe, va, size + pad, absolute)
        body_reports.append(dict(address=at, symbol=name, source_address=va, owner=module,
             size=size, int3=pad, sha256=digest(canonical), rel32=calls, absolute=absolute))
    by_address = {r['address']: r for r in body_reports}
    edges = [(0x454BF0, 0x454C4D, 0x421890), (0x421890, 0x4218D7, 0x421050),
             (0x421050, 0x4210F7, 0x420D90)]
    for caller, site, callee in edges:
        require(any(r['offset'] == site - caller + 1 and r['target'] == callee
                    for r in by_address[caller]['rel32']), 'Design erase exact caller edge differs')
    return dict(bodies=body_reports, eh=eh_reports, edges=edges, throw_metadata=metadata,
                throw=throw_witness(pe, game, functions, symbols, read))
