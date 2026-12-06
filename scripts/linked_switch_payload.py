"""Complete PE envelopes for guarded switches, including their selector data."""
import hashlib
import struct

import capstone
from capstone import x86_const as x

from coff_switch_payload import validate_contract


def relocations(pe, start, size):
    if not hasattr(pe, 'DIRECTORY_ENTRY_BASERELOC') and hasattr(pe, 'parse_data_directories'):
        pe.parse_data_directories(directories=[5])
    base = pe.OPTIONAL_HEADER.ImageBase
    return [(base + entry.rva - start, entry.type)
            for block in getattr(pe, 'DIRECTORY_ENTRY_BASERELOC', [])
            for entry in block.entries
            if start <= base + entry.rva < start + size and entry.type]


def compact_selector(load, jump):
    if (load is None or load.mnemonic != 'movzx' or len(load.operands) != 2
            or load.address + load.size != jump.address):
        raise ValueError('compact switch requires its adjacent byte selector load')
    dst, src = load.operands
    if (dst.type != x.X86_OP_REG or dst.size != 4 or dst.reg != jump.operands[0].mem.index
            or src.type != x.X86_OP_MEM or src.size != 1 or not src.mem.base
            or src.mem.index or src.mem.segment or load.disp_size != 4):
        raise ValueError('compact switch selector and dispatch registers differ')
    return src.mem


def inspect_dispatch(rows, index, jump, start, entries, map_size, allow_guard_stack_store):
    operand = jump.operands[0]
    memory = operand.mem
    if (jump.mnemonic != 'jmp' or memory.base or not memory.index
            or memory.segment or memory.scale != 4 or jump.disp_size != 4 or index < 2):
        raise ValueError('dense switch dispatch must index absolute dword destinations')
    compare, above = rows[index - 2:index]
    protected = {jump.address}
    load = None
    selector = memory.index
    if map_size:
        if index < 3:
            raise ValueError('compact switch lacks its unsigned index bound')
        load = rows[index - 1]
        selector = compact_selector(load, jump).base
        protected.add(load.address)
        compare, above = rows[index - 3:index - 1]
    if not map_size and allow_guard_stack_store and index >= 3 and compare.mnemonic == 'mov':
        dst, src = compare.operands
        if (dst.type != x.X86_OP_MEM or dst.size != 4 or dst.mem.base != x.X86_REG_ESP
                or dst.mem.index or dst.mem.segment or src.type != x.X86_OP_REG):
            raise ValueError('switch caller guard only permits a flag-neutral stack store')
        protected.add(compare.address)
        compare = rows[index - 3]
    protected.add(above.address)
    if (compare.mnemonic != 'cmp' or len(compare.operands) != 2
            or compare.operands[0].type != x.X86_OP_REG
            or compare.operands[0].reg != selector
            or compare.operands[0].size != 4
            or compare.operands[1].type != x.X86_OP_IMM
            or compare.operands[1].imm != (map_size or entries) - 1
            or above.mnemonic != 'ja' or above.operands[0].type != x.X86_OP_IMM):
        raise ValueError('dense switch lacks its unsigned index bound')
    return (memory.disp & 0xffffffff) - start, load, protected


def layout(core, pe, raw, start, entries, *, code_size=None, expected=None,
           allow_guard_stack_store=False, map_size=0, alignment_sites=(), additional=()):
    decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    decoder.detail = True
    rows, jumps = [], []
    extent = start + len(raw)
    for instruction in decoder.disasm(raw, start):
        if instruction.address >= extent:
            break
        rows.append(instruction)
        if core.is_branch(instruction) and instruction.operands[0].type == x.X86_OP_MEM:
            jumps.append((len(rows) - 1, instruction))
            extent = min(extent, instruction.operands[0].mem.disp & 0xffffffff)
        if not additional and instruction.mnemonic == 'ret':
            break
    return_index = next((i for i in reversed(range(len(rows))) if rows[i].mnemonic == 'ret'), None)
    if return_index is None:
        raise ValueError('dense switch needs its complete RET boundary')
    rows = rows[:return_index + 1]
    end = rows[-1].address + rows[-1].size
    size = end - start
    if code_size is not None and size != code_size:
        raise ValueError('dense switch target callable boundary differs')
    if len(jumps) != 1 + len(additional) or any(i > return_index for i, _ in jumps):
        raise ValueError('switch envelope has an unexpected indirect dispatch count')

    tables, switches, protected, fields, dispatch_fields = [], {}, set(), set(), set()
    suffix_end = size
    for (index, jump), table in zip(jumps, [{'table_entries': entries, 'map_size': map_size}, *additional]):
        count, selectors = table['table_entries'], table.get('map_size', 0)
        offset, load, guarded = inspect_dispatch(rows, index, jump, start, count, selectors,
                                                allow_guard_stack_store)
        alignment = raw[suffix_end:offset]
        map_offset = offset + count * 4
        if (offset < suffix_end or (start + offset) % 4 or map_offset + selectors > len(raw)
                or alignment not in (b'', b'\x90', b'\x8b\xff', b'\x8d\x49\x00')):
            raise ValueError('dense switch has unaccounted alignment or trailing bytes')
        record = dict(table_offset=offset, jump_offset=jump.address - start,
                      alignment_hex=alignment.hex(), table_entries=count)
        words = list(struct.unpack_from('<' + 'I' * count, raw, offset))
        dispatch = {'table': start + offset, 'destinations': words}
        if load is not None:
            if ((load.operands[1].mem.disp & 0xffffffff) != start + map_offset
                    or set(raw[map_offset:map_offset + selectors]) != set(range(count))):
                raise ValueError('compact switch index map differs or escapes its destinations')
            record.update(map_offset=map_offset, map_size=selectors, load_offset=load.address - start)
            dispatch.update(load=load.address, map=start + map_offset)
            dispatch_fields.add(load.address - start + load.disp_offset)
        tables.append(record)
        switches[jump.address] = dispatch
        protected.update(guarded)
        fields.update(offset + i * 4 for i in range(count))
        dispatch_fields.add(jump.address - start + jump.disp_offset)
        suffix_end = map_offset + selectors
    if suffix_end != len(raw):
        raise ValueError('dense switch has unaccounted alignment or trailing bytes')
    if expected is not None and expected != tables:
        raise ValueError('switch target table/dispatch/alignment differs')
    by = {instruction.address: instruction for instruction in rows}
    if any(destination not in by or destination in protected
           for s in switches.values() for destination in s['destinations']):
        raise ValueError('dense switch destination is not an owned case instruction')
    for instruction in rows:
        if not (core.is_branch(instruction) or instruction.group(capstone.CS_GRP_CALL)):
            continue
        if instruction.operands[0].type != x.X86_OP_IMM:
            continue
        destination = instruction.operands[0].imm
        if destination in protected:
            raise ValueError('dense switch branch bypasses its index guard')
        if instruction.group(capstone.CS_GRP_CALL) and start <= destination < end:
            raise ValueError('dense switch has an internal call boundary')
    records = relocations(pe, start, len(raw))
    suffix = [(at, kind) for at, kind in records if at >= size]
    directories = getattr(pe.OPTIONAL_HEADER, 'DATA_DIRECTORY', [])
    fixed_target = (expected is not None and not records
                    and getattr(getattr(pe, 'FILE_HEADER', None), 'Characteristics', 0) & 1
                    and len(directories) > 5
                    and (directories[5].VirtualAddress, directories[5].Size) == (0, 0))
    # The hash-pinned game is fixed at its original base and strips relocations.
    # The compiler-generated comparison DLL must still own every HIGHLOW field.
    if not fixed_target and (len(suffix) != len(fields) or {at for at, _ in suffix} != fields
            or any(kind != 3 for _, kind in suffix)
            or any([kind for at, kind in records if at == field] != [3]
                   for field in dispatch_fields)):
        raise ValueError('switch needs every PE HIGHLOW dispatch/table relocation')
    pads = set(alignment_sites)
    # Different loop entries can skip different alignment in the two builds.
    # The CFG checker still validates each skipped instruction and compares its bytes.
    if additional and code_size is None:
        core.decode_closed_body(raw[:size], start, switches=switches, inferred_alignment=pads)
    else:
        core.decode_closed_body(raw[:size], start, switches=switches, alignment_sites=pads)
    return {'code_size': size, 'tables': tables, 'switches': switches, 'alignment_sites': pads}


def envelope(core, function, pe, game, raw, start, address, code_size, read_target,
             *, caller_only=False):
    contract = function['switch_payload']
    tables = validate_contract(contract, code_size)
    map_size = contract.get('map_size', 0)
    alignment = {int(site, 0) for site in function.get('alignment_sites', [])}
    if 'private_from' in function:
        witness = function['private_from']
        # The linked comparator independently replays the exact caller and
        # proves its direct edge before comparing this compact switch body.
        if (caller_only or not map_size or not isinstance(witness, dict)
                or set(witness) != {'caller', 'site', 'through_exact_caller'}
                or witness['through_exact_caller'] is not True):
            raise ValueError('private linked switch requires a direct exact caller and a compact selector')
    additional = tables[1:]
    if ((additional and (len(tables) != 2 or not all('map_size' in t for t in tables)
                         or caller_only or 'private_from' in function))
            or any(key in contract for key in ('tail_jumps', 'virtual_tail_jumps'))
            or (map_size and caller_only) or (alignment and not map_size)
            or any(key in function for key in (
                'private_global', 'private_texture_global', 'vtable_entry',
                'error_tails', 'contiguous_span', 'owned_extent'))):
        raise ValueError('unsupported linked switch envelope')
    native = read_target(address, contract['size'])
    if len(native) != contract['size'] or hashlib.sha256(native).hexdigest() != contract['sha256']:
        raise ValueError('complete switch target size/hash differs')
    target = layout(core, game, native, address, contract['table_entries'],
                    code_size=code_size, expected=tables, map_size=map_size,
                    alignment_sites=alignment, additional=additional)
    source = layout(core, pe, raw, start, contract['table_entries'],
                    allow_guard_stack_store=caller_only, map_size=map_size, additional=additional,
                    alignment_sites=() if additional else {start + site - address for site in alignment})
    return source, target, native


def finish(source, raw, canonical, start, address, native):
    payload = bytearray(canonical + raw[source['code_size']:])
    jump_words, maps = [], []
    for dispatch in source['switches'].values():
        table_offset = dispatch['table'] - start
        for i, destination in enumerate(dispatch['destinations']):
            rebased = address + destination - start
            struct.pack_into('<I', payload, table_offset + i * 4, rebased)
            jump_words.append({'source_address': destination, 'address': rebased})
    for table in source['tables']:
        if 'map_offset' in table:
            offset = table['map_offset']
            maps.append({'offset': offset, 'bytes_hex': raw[offset:offset + table['map_size']].hex()})
    first = source['tables'][0]
    return bytes(payload), {
        'result': 'exact' if payload == native else 'mismatch',
        'target_payload_sha256': hashlib.sha256(native).hexdigest(),
        'canonical_payload_sha256': hashlib.sha256(payload).hexdigest(),
        'target_payload_size': len(native), 'source_payload_size': len(payload),
        'source_code_size': source['code_size'],
        'source_table_offset': first['table_offset'],
        'source_alignment_hex': first['alignment_hex'],
        **({'source_index_map': maps[0]} if len(maps) == 1 else {}),
        **({'source_tables': source['tables'], 'source_index_maps': maps,
            'source_padding_offsets': sorted(site - start for site in source['alignment_sites'])}
           if len(maps) > 1 else {}),
        'replayed_jump_words': jump_words,
    }
