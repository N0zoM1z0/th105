"""Complete PE envelopes for one guarded switch with a shared return."""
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


def layout(core, pe, raw, start, entries, *, code_size=None, expected=None,
           allow_guard_stack_store=False, map_size=0, alignment_sites=()):
    decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    decoder.detail = True
    rows = []
    for instruction in decoder.disasm(raw, start):
        rows.append(instruction)
        if instruction.mnemonic == 'ret':
            break
    if not rows or rows[-1].mnemonic != 'ret':
        raise ValueError('dense switch needs its complete shared RET boundary')
    end = rows[-1].address + rows[-1].size
    size = end - start
    if code_size is not None and size != code_size:
        raise ValueError('dense switch target callable boundary differs')
    jumps = [(index, instruction) for index, instruction in enumerate(rows)
             if core.is_branch(instruction) and instruction.operands[0].type == x.X86_OP_MEM]
    if len(jumps) != 1:
        raise ValueError('dense switch needs one indirect dispatch')
    index, jump = jumps[0]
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
    offset = (memory.disp & 0xffffffff) - start
    alignment = raw[size:offset]
    map_offset = offset + entries * 4
    if (offset < size or (start + offset) % 4
            or alignment not in (b'', b'\x90', b'\x8b\xff', b'\x8d\x49\x00')
            or len(raw) != map_offset + map_size):
        raise ValueError('dense switch has unaccounted alignment or trailing bytes')
    if expected is not None and (
            expected['table_offset'] != offset or expected['jump_offset'] != jump.address - start
            or expected['alignment_hex'] != alignment.hex()):
        raise ValueError('dense switch target table/dispatch/alignment differs')
    if load is not None and (
            (load.operands[1].mem.disp & 0xffffffff) != start + map_offset
            or set(raw[map_offset:]) != set(range(entries))
            or expected is not None and (expected['map_offset'] != map_offset
                                         or expected['load_offset'] != load.address - start)):
        raise ValueError('compact switch index map differs or escapes its destinations')
    if load is not None and not any(i.address == above.operands[0].imm for i in rows):
        raise ValueError('compact switch default is not an owned instruction')
    words = struct.unpack_from('<' + 'I' * entries, raw, offset)
    by = {instruction.address: instruction for instruction in rows}
    if any(destination not in by or destination in protected for destination in words):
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
    fields = {offset + i * 4 for i in range(entries)}
    dispatch_fields = [jump.address - start + jump.disp_offset]
    if load is not None:
        dispatch_fields.append(load.address - start + load.disp_offset)
    records = relocations(pe, start, len(raw))
    suffix = [(at, kind) for at, kind in records if at >= size]
    directories = getattr(pe.OPTIONAL_HEADER, 'DATA_DIRECTORY', [])
    fixed_target = (expected is not None and not records
                    and getattr(getattr(pe, 'FILE_HEADER', None), 'Characteristics', 0) & 1
                    and len(directories) > 5
                    and (directories[5].VirtualAddress, directories[5].Size) == (0, 0))
    # The hash-pinned game is fixed at its original base and strips relocations.
    # The compiler-generated comparison DLL must still own every HIGHLOW field.
    if not fixed_target and (len(suffix) != entries or {at for at, _ in suffix} != fields
            or any(kind != 3 for _, kind in suffix)
            or any([kind for at, kind in records if at == field] != [3]
                   for field in dispatch_fields)):
        raise ValueError('switch needs every PE HIGHLOW dispatch/table relocation')
    dispatch = {'table': start + offset, 'destinations': list(words)}
    if load is not None:
        dispatch.update(load=load.address, map=start + map_offset)
    switches = {jump.address: dispatch}
    core.decode_closed_body(raw[:size], start, switches=switches, alignment_sites=set(alignment_sites))
    return {'code_size': size, 'table_offset': offset, 'jump_offset': jump.address - start,
            'alignment_hex': alignment.hex(), 'destinations': list(words), 'switches': switches,
            **({'map_offset': map_offset} if load is not None else {})}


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
    if (len(tables) != 1 or any(key in contract for key in ('tail_jumps', 'virtual_tail_jumps'))
            or (map_size and caller_only) or (alignment and not map_size)
            or any(key in function for key in (
                'private_global', 'private_texture_global', 'vtable_entry',
                'error_tails', 'contiguous_span', 'owned_extent'))):
        raise ValueError('linked switch requires one shared-return envelope')
    native = read_target(address, contract['size'])
    if len(native) != contract['size'] or hashlib.sha256(native).hexdigest() != contract['sha256']:
        raise ValueError('complete switch target size/hash differs')
    target = layout(core, game, native, address, contract['table_entries'],
                    code_size=code_size, expected=contract, map_size=map_size, alignment_sites=alignment)
    source = layout(core, pe, raw, start, contract['table_entries'],
                    allow_guard_stack_store=caller_only, map_size=map_size,
                    alignment_sites={start + site - address for site in alignment})
    return source, target, native


def finish(source, raw, canonical, start, address, native):
    suffix = raw[source['code_size']:source['table_offset']]
    rebased = [address + destination - start for destination in source['destinations']]
    payload = canonical + suffix + struct.pack('<' + 'I' * len(rebased), *rebased)
    indices = raw[source['map_offset']:] if 'map_offset' in source else b''
    payload += indices
    return payload, {
        'result': 'exact' if payload == native else 'mismatch',
        'target_payload_sha256': hashlib.sha256(native).hexdigest(),
        'canonical_payload_sha256': hashlib.sha256(payload).hexdigest(),
        'target_payload_size': len(native), 'source_payload_size': len(payload),
        'source_code_size': source['code_size'],
        'source_table_offset': source['table_offset'],
        'source_alignment_hex': source['alignment_hex'],
        **({'source_index_map': {'offset': source['map_offset'], 'bytes_hex': indices.hex()}} if indices else {}),
        'replayed_jump_words': [{'source_address': destination, 'address': rebased[i]}
                               for i, destination in enumerate(source['destinations'])],
    }
