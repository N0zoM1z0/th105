"""Fail-closed complete compact-switch envelopes, without native toolchains."""
import copy
import hashlib
import json
from pathlib import Path
import struct
import sys
import types
import unittest
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'scripts'))
import coff_switch_payload as payload
import build


def fixture(spill=False, compare=b'\x83\xf8\x01', default_code=b'\x31\xc0\xc3'):
    address = 0x401000
    middle = bytes.fromhex('885c2416') if spill else b''
    load = len(compare) + len(middle) + 2
    jump = load + 7
    case0, case1, default = jump + 7, jump + 10, jump + 16
    code_size = default + len(default_code)
    table, index = code_size + 1, code_size + 9
    body = (compare + middle + b'\x77' + bytes([default - load])
            + b'\x0f\xb6\x90' + struct.pack('<I', address + index)
            + b'\xff\x24\x95' + struct.pack('<I', address + table)
            + b'\x31\xc0\xc3' + b'\xb8\x01\x00\x00\x00\xc3'
            + default_code + b'\x90'
            + struct.pack('<II', address + case0, address + case1) + b'\x00\x01')
    contract = dict(size=len(body), sha256=hashlib.sha256(body).hexdigest(),
                    alignment_hex='90', table_offset=table, table_entries=2,
                    map_offset=index, map_size=2, load_offset=load, jump_offset=jump)
    relocations = [(load + 3, 6, '$MAP'), (jump + 3, 6, '$TABLE'),
                   (table, 6, '$CASE0'), (table + 4, 6, '$CASE1')]
    return body, address, code_size, contract, relocations


def changed(raw, contract, offset, value):
    raw = bytearray(raw)
    raw[offset:offset + len(value)] = value
    raw = bytes(raw)
    contract = dict(contract, sha256=hashlib.sha256(raw).hexdigest())
    return raw, contract


class CompactSwitchTests(unittest.TestCase):
    def test_owned_code_boundary_keeps_remote_code_inside_the_payload(self):
        body, address, size, contract, relocations = fixture()
        rows = [dict(address=hex(address), size='4')]
        function = dict(address=hex(address), owned_extent=True)
        with mock.patch('function_byte_ownership.load', return_value={
                address: dict(extent_end=address + size - 1)}) as load:
            boundary = payload.function_code_size(function, rows, require_bytes=True)
        load.assert_called_once_with({address: rows[0]}, require_bytes=True)
        self.assertEqual(boundary, size)
        self.assertEqual(payload.inspect(body, body, address, boundary, contract,
                                        relocations)['reachable_code_bytes'], size)
        with self.assertRaises(ValueError):
            payload.validate_contract(contract, int(rows[0]['size']))

    def test_owned_payload_requires_attested_ownership_and_one_boundary_mode(self):
        function = dict(address='0x401000', owned_extent=True)
        rows = [dict(address='0x401000', size='4')]
        with mock.patch('function_byte_ownership.load', return_value={}):
            with self.assertRaisesRegex(ValueError, 'reviewed function-byte ownership'):
                payload.function_code_size(function, rows, require_bytes=True)
        with mock.patch('function_byte_ownership.load', side_effect=ValueError('chunk hash differs')):
            with self.assertRaisesRegex(ValueError, 'chunk hash differs'):
                payload.function_code_size(function, rows, require_bytes=True)
        with self.assertRaisesRegex(ValueError, 'contiguous span'):
            payload.function_code_size(dict(function, contiguous_span=True), rows)
        self.assertEqual(payload.function_code_size(dict(address='0x401000'), rows), 4)

    def test_entire_payload_and_optional_flags_preserving_spill(self):
        for spill in (False, True):
            b, a, n, c, r = fixture(spill)
            out = payload.inspect(b, b, a, n, c, r)
            self.assertEqual(out['reachable_code_bytes'], n)
            self.assertEqual(out['payload_size'], len(b))
            self.assertEqual(out['canonical_payload_sha256'], out['target_payload_sha256'])

    def test_final_internal_jump_closes_the_callable_without_metadata_fallthrough(self):
        # The last Alice block jumps back into an earlier shared exit.
        body, address, size, contract, relocs = fixture(default_code=bytes.fromhex('90ebf4'))
        report = payload.inspect(body, body, address, size, contract, relocs)
        self.assertEqual(report['reachable_code_bytes'], size)

    def test_final_jump_cannot_fall_through_escape_or_bypass_a_switch_guard(self):
        for ending in ('9075f4', '90eb01', '90ebf5', '90ebe6'):
            body, address, size, contract, relocs = fixture(default_code=bytes.fromhex(ending))
            with self.subTest(ending=ending), self.assertRaises(ValueError):
                payload.inspect(body, body, address, size, contract, relocs)

    def test_contract_fields_types_and_partition_are_exact(self):
        b, a, n, c, r = fixture()
        for patch in ({'extra': 1}, {'size': True}, {'table_offset': c['table_offset'] + 1},
                      {'map_offset': c['map_offset'] - 1}, {'map_size': 0},
                      {'table_entries': 257}, {'sha256': 'x' * 64}, {'alignment_hex': '00'}):
            with self.subTest(patch=patch), self.assertRaises(ValueError):
                payload.validate_contract(dict(c, **patch), n)

    def test_hash_and_every_payload_byte_and_length_are_required(self):
        b, a, n, c, r = fixture()
        for source, target, contract in [(b[:-1], b, c), (b + b'\xcc', b, c),
                (b, b[:-1], c), (b[:-1] + b'\x00', b, c),
                (b, b, dict(c, sha256='0' * 64))]:
            with self.assertRaises(ValueError):
                payload.inspect(source, target, a, n, contract, r)

    def test_jump_words_and_indices_must_own_all_valid_cases(self):
        b, a, n, c, r = fixture()
        patches = [(c['map_offset'], b'\x02'), (c['map_offset'], b'\x01'),
                   (c['table_offset'], struct.pack('<I', a + n)),
                   (c['table_offset'], struct.pack('<I', a + c['jump_offset'])),
                   (c['table_offset'], struct.pack('<I', a + 1)),
                   (c['table_offset'] + 4, b[c['table_offset']:c['table_offset'] + 4])]
        for at, value in patches:
            raw, contract = changed(b, c, at, value)
            with self.subTest(offset=at), self.assertRaises(ValueError):
                payload.inspect(raw, raw, a, n, contract, r)

    def test_unsigned_guard_index_and_direct_metadata_operands_are_required(self):
        b, a, n, c, r = fixture()
        patches = [(2, b'\x02'), (3, b'\x75'),
                   (c['load_offset'] + 3, struct.pack('<I', a + c['map_offset'] + 1)),
                   (c['jump_offset'] + 2, b'\x85'),
                   (c['jump_offset'] + 3, struct.pack('<I', a + c['table_offset'] + 4))]
        for at, value in patches:
            raw, contract = changed(b, c, at, value)
            with self.subTest(offset=at), self.assertRaises(ValueError):
                payload.inspect(raw, raw, a, n, contract, r)

    def test_scheduled_integer_stack_spill_must_be_one_byte(self):
        b, a, n, c, r = fixture(True)
        for at, value in [(3, b'\x80'), (4, b'\x5d'), (3, b'\x89'), (6, b'\xff')]:
            raw, contract = changed(b, c, at, value)
            with self.subTest(offset=at), self.assertRaises(ValueError):
                payload.inspect(raw, raw, a, n, contract, r)

    def test_hud_screen_space_store_preserves_the_bound_and_guard(self):
        body, address, size, contract, relocations = fixture(
            compare=bytes.fromhex('90 83f801 c6813401000001'))
        payload.inspect(body, body, address, size, contract, relocations)
        for at, value in [(5, b'\x82'), (6, b'\x35'), (10, b'\x00')]:
            wrong, updated = changed(body, contract, at, value)
            with self.subTest(at=at), self.assertRaisesRegex(ValueError, 'unsupported instruction'):
                payload.inspect(wrong, wrong, address, size, updated, relocations)

    def test_scheduled_float_store_preserves_the_bound_and_guard(self):
        # Sakuya story730 keeps zero on x87 while writing its first packet field.
        body, address, size, contract, relocations = fixture(
            compare=bytes.fromhex('d9ee83f801d954247c'),
            default_code=bytes.fromhex('31c031d2c3'))
        payload.inspect(body, body, address, size, contract, relocations)
        for store in ('dd5c247c', 'd954847c'):
            body, address, size, contract, relocations = fixture(
                compare=bytes.fromhex('d9ee83f801' + store),
                default_code=bytes.fromhex('31c031d2c3'))
            with self.subTest(store=store), self.assertRaises(ValueError):
                payload.inspect(body, body, address, size, contract, relocations)

    def test_scheduled_absolute_float_load_preserves_the_bound_and_guard(self):
        # Iku object900 schedules fld dword ptr [6.0f] between cmp and ja without touching EFLAGS.
        body, address, size, contract, relocations = fixture(
            compare=bytes.fromhex('d9ee83f801d905d8d16c00'),
            default_code=bytes.fromhex('31c0c3'))
        payload.inspect(body, body, address, size, contract, relocations)
        for load, tail in (('dd05d8d16c00', '31c0c3'),
                           ('d9442410', '31c031d2c3'),
                           ('d90485d8d16c00', '9031c0c3')):
            body, address, size, contract, relocations = fixture(
                compare=bytes.fromhex('d9ee83f801' + load),
                default_code=bytes.fromhex(tail))
            with self.subTest(load=load), self.assertRaises(ValueError):
                payload.inspect(body, body, address, size, contract, relocations)

    def test_scheduled_yukari_lea_ebp_ebx_and_mov_ebx_2_preserve_bound(self):
        # Yukari object811 schedules lea ebp, [ebx+2] and object854 schedules mov ebx, 2 between cmp and ja.
        for cmp_hex in ('90 83f801 8d6b02', '909090 83f801 bb02000000'):
            body, address, size, contract, relocations = fixture(
                compare=bytes.fromhex(cmp_hex))
            with self.subTest(cmp_hex=cmp_hex):
                payload.inspect(body, body, address, size, contract, relocations)
        for bad_hex in ('83f801 8d6c1b02', '909090 83f801 bb03000000'):
            body, address, size, contract, relocations = fixture(
                compare=bytes.fromhex(bad_hex))
            with self.subTest(bad_hex=bad_hex), self.assertRaises(ValueError):
                payload.inspect(body, body, address, size, contract, relocations)

    def test_register_bound_must_be_constant_on_every_incoming_path(self):
        compare = b'\x90' * 8 + bytes.fromhex('bb01000000 90909090 3bc3')
        body, address, size, contract, relocs = fixture(compare=compare)
        payload.inspect(body, body, address, size, contract, relocs)
        patches = ((9, b'\x02', 'reaching constant'),
                   (13, b'\xb3\x00', 'reaching constant'),
                   (0, b'\x75\x0b', 'branch escapes code or bypasses'),
                   (0, b'\xe8\x08\x00\x00\x00', 'call bypasses'))
        for offset, value, message in patches:
            raw, updated_contract = changed(body, contract, offset, value)
            with self.subTest(value=value), self.assertRaisesRegex(ValueError, message):
                payload.inspect(raw, raw, address, size, updated_contract, relocs)

    def test_register_bound_can_be_derived_from_another_nonvolatile_constant(self):
        # A branch forces CFG proof of MOV EBP,5; LEA EBX,[EBP-4]; CMP EAX,EBX.
        compare = bytes.fromhex('909090 bd05000000 8d5dfc eb00 3bc3')
        body, address, size, contract, relocs = fixture(compare=compare)
        payload.inspect(body, body, address, size, contract, relocs)
        mutations = ((4, b'\x04'), (0, b'\x75\x06'),
                     (3, bytes.fromhex('66bd050090')), (8, bytes.fromhex('8d1c28')))
        for offset, replacement in mutations:
            wrong, updated = changed(body, contract, offset, replacement)
            with self.subTest(offset=offset), self.assertRaisesRegex(ValueError, 'reaching constant'):
                payload.inspect(wrong, wrong, address, size, updated, relocs)

        compare = bytes.fromhex('909090 bd01000000 8bdd eb00 90 3bc3')
        body, address, size, contract, relocs = fixture(compare=compare)
        payload.inspect(body, body, address, size, contract, relocs)
        wrong, updated = changed(body, contract, 8, bytes.fromhex('8bd8'))
        with self.assertRaisesRegex(ValueError, 'reaching constant'):
            payload.inspect(wrong, wrong, address, size, updated, relocs)

    def test_scheduled_fstp_requires_a_dword_stack_slot(self):
        body, address, size, contract, relocs = fixture(spill=True)
        raw, updated_contract = changed(body, contract, 3, bytes.fromhex('d95c2428'))
        payload.inspect(raw, raw, address, size, updated_contract, relocs)
        for spill in ('dd5c2428', 'd95c24fc'):
            raw, updated_contract = changed(body, contract, 3, bytes.fromhex(spill))
            with self.subTest(spill=spill), self.assertRaisesRegex(ValueError, 'unsupported instruction'):
                payload.inspect(raw, raw, address, size, updated_contract, relocs)
        rx_body, rx_addr, rx_size, rx_contract, rx_relocs = fixture(
            compare=bytes.fromhex('9090 83f801 d99e80030000'))
        payload.inspect(rx_body, rx_body, rx_addr, rx_size, rx_contract, rx_relocs)
        bad_rx, bad_rx_contract = changed(rx_body, rx_contract, 5, bytes.fromhex('dd9e80030000'))
        with self.assertRaisesRegex(ValueError, 'unsupported instruction'):
            payload.inspect(bad_rx, bad_rx, rx_addr, rx_size, bad_rx_contract, rx_relocs)

    def test_scheduled_edi_save_and_constant_keep_the_selector(self):
        compare = bytes.fromhex('9090 83f801 57 bf01000000')
        body, address, size, contract, relocs = fixture(compare=compare)
        payload.inspect(body, body, address, size, contract, relocs)

        for offset, replacement in ((5, b'\x50'), (6, b'\xb8'), (7, b'\x03')):
            raw, updated = changed(body, contract, offset, replacement)
            with self.subTest(offset=offset), self.assertRaisesRegex(ValueError, 'unsupported instruction'):
                payload.inspect(raw, raw, address, size, updated, relocs)

    def test_scheduled_ebx_seven_preserves_selector_flags_and_guard_entry(self):
        # Tenshi story720: cmp eax, limit; mov ebx, 7; ja default.
        compare = b'\x90' * 11 + bytes.fromhex('83f801 bb07000000')
        body, address, size, contract, relocs = fixture(compare=compare)
        payload.inspect(body, body, address, size, contract, relocs)
        for replacement in ('b807000000', '66bb070090', '83c3079090', 'bb06000000'):
            bad, updated = changed(body, contract, 14, bytes.fromhex(replacement))
            with self.subTest(replacement=replacement), self.assertRaises(ValueError):
                payload.inspect(bad, bad, address, size, updated, relocs)
        bad, updated = changed(body, contract, 0, bytes.fromhex('750c'))
        with self.assertRaisesRegex(ValueError, 'branch escapes code or bypasses'):
            payload.inspect(bad, bad, address, size, updated, relocs)

    def test_scheduled_boost_byte_flag_cannot_touch_the_selector(self):
        compare = bytes.fromhex('9090 83f801 b301')
        body, address, size, contract, relocs = fixture(compare=compare)
        payload.inspect(body, body, address, size, contract, relocs)
        with self.assertRaisesRegex(ValueError, 'unsupported instruction'):
            bad, updated = changed(body, contract, 5, bytes.fromhex('b001'))
            payload.inspect(bad, bad, address, size, updated, relocs)
        bad, updated = changed(body, contract, 3, b'\xfb')
        bad, updated = changed(bad, updated, contract['load_offset'] + 2, b'\x93')
        with self.assertRaisesRegex(ValueError, 'unsupported instruction'):
            payload.inspect(bad, bad, address, size, updated, relocs)

    def test_scheduled_boost_output_and_eh_state_stores(self):
        address = 0x401000
        prefix = bytes.fromhex('83fa01 89bc2480000000 c744241801000000 7708')
        code = prefix + bytes.fromhex('ff2495') + struct.pack('<I', address + 32) + bytes.fromhex('c333c0c3')
        body = code + b'\x90' + struct.pack('<II', address + 27, address + 28)
        contract = dict(size=len(body), sha256=hashlib.sha256(body).hexdigest(),
                        alignment_hex='90', table_offset=32, table_entries=2, jump_offset=20)
        relocs = [(at, 6, '$TABLE') for at in (23, 32, 36)]
        payload.inspect(body, body, address, len(code), contract, relocs)
        for offset, value in ((4, b'\xb4'), (6, b'\x84'), (13, b'\x1c'), (14, b'\x02')):
            bad, updated = changed(body, contract, offset, value)
            with self.subTest(offset=offset), self.assertRaisesRegex(ValueError, 'unsupported instruction'):
                payload.inspect(bad, bad, address, len(code), updated, relocs)

    def test_scheduled_edi_five_and_lea_ebp_preserve_flags(self):
        # cmp eax, 1; mov edi, 5; lea ebp, [edi + 0x73]
        compare = bytes.fromhex('83f801 bf05000000 8d6f73')
        body, address, size, contract, relocs = fixture(compare=compare)
        payload.inspect(body, body, address, size, contract, relocs)
        # Clobbering selector eax with lea eax, [edi + 0x73] must fail.
        bad, updated = changed(body, contract, 8, bytes.fromhex('8d4773'))
        with self.assertRaisesRegex(ValueError, 'unsupported instruction'):
            payload.inspect(bad, bad, address, size, updated, relocs)

    def test_cfg_register_bound_across_early_return_and_negative_clobber(self):
        # 3x nop; mov ebp, 1; test eax, eax; jne +1; ret; cmp eax, ebp; ja default; ...
        compare = bytes.fromhex('909090 bd01000000 85c0 7501 c3 3bc5')
        body, address, size, contract, relocs = fixture(compare=compare)
        payload.inspect(body, body, address, size, contract, relocs)
        # Wrong constant (mov ebp, 2) must fail.
        wrong, updated = changed(body, contract, 4, b'\x02')
        with self.assertRaisesRegex(ValueError, 'reaching constant'):
            payload.inspect(wrong, wrong, address, size, updated, relocs)
        # Path bypassing mov ebp, 1 must fail.
        bypass_compare = bytes.fromhex('90 85c0 7405 bd01000000 7501 c3 3bc5')
        b2, a2, s2, c2, r2 = fixture(compare=bypass_compare)
        with self.assertRaisesRegex(ValueError, 'reaching constant'):
            payload.inspect(b2, b2, a2, s2, c2, r2)

    def test_scheduled_edx_constant_and_lea_ecx_preserve_selector_and_guard(self):
        # Youmu action720: cmp eax, limit; mov edx, 10; lea ecx, [edx+10]; ja default.
        compare = bytes.fromhex('9090909090909090 83f801 ba0a000000 8d4a0a')
        body, address, size, contract, relocs = fixture(compare=compare)
        payload.inspect(body, body, address, size, contract, relocs)
        for offset, value in ((11, b'\xb8'),       # MOV clobbers selector EAX.
                              (16, b'\x8d\x42\x0a'),  # LEA clobbers selector EAX.
                              (16, b'\x83\xc1\x0a'),  # ADD clobbers CMP flags.
                              (16, b'\x8d\x4c\x0a')):  # Truncated/indexed LEA.
            bad, updated = changed(body, contract, offset, value)
            with self.subTest(value=value), self.assertRaises(ValueError):
                payload.inspect(bad, bad, address, size, updated, relocs)
        for destination in (11, 16):
            bad, updated = changed(body, contract, 0, bytes((0x75, destination - 2)))
            with self.subTest(destination=destination), self.assertRaisesRegex(
                    ValueError, 'branch escapes code or bypasses'):
                payload.inspect(bad, bad, address, size, updated, relocs)

    def test_scheduled_udonge_ebp_one_and_lea_ecx_from_edi_preserve_selector(self):
        # Udonge object817: cmp eax, 7; mov ebp, 1; ja. object920: cmp eax, 16; lea ebp, [edi+8]; lea ecx, [edi-4]; ja.
        compare = bytes.fromhex('9090909090 83f801 bd01000000 8d6f08 8d4ffc')
        body, address, size, contract, relocs = fixture(compare=compare)
        payload.inspect(body, body, address, size, contract, relocs)
        for offset, value in ((8, bytes.fromhex('bd03000000')),  # Unobserved EBP constant.
                              (16, bytes.fromhex('8d4efc')),      # LEA ECX from ESI.
                              (16, bytes.fromhex('8d47fc'))):     # LEA clobbers selector EAX.
            bad, updated = changed(body, contract, offset, value)
            with self.subTest(value=value), self.assertRaisesRegex(
                    ValueError, 'unsupported instruction between compact-switch bound and guard'):
                payload.inspect(bad, bad, address, size, updated, relocs)

    def test_local_relocations_cannot_be_missing_duplicated_or_added_to_map(self):
        b, a, n, c, r = fixture()
        bad = [r[:-1], r + [r[-1]], r + [(c['map_offset'], 6, '$FAKE')],
               [(o, 20 if o == c['table_offset'] else k, s) for o, k, s in r],
               [(o, k, 'external' if o == c['table_offset'] else s) for o, k, s in r],
               r[1:], [(o, k, 'external' if o == c['load_offset'] + 3 else s) for o, k, s in r]]
        for relocs in bad:
            with self.assertRaises(ValueError):
                payload.inspect(b, b, a, n, c, relocs)

    def test_additional_indirect_branch_is_not_a_switch_waiver(self):
        b, a, n, c, r = fixture()
        case1 = c['jump_offset'] + 10
        raw, contract = changed(b, c, case1, b'\xff\xe0\x90\x90\x90\xc3')
        with self.assertRaises(ValueError):
            payload.inspect(raw, raw, a, n, contract, r)

    def test_virtual_tail_needs_a_slot_load_and_frame_restore(self):
        vtail = bytes.fromhex('8b068b50145f8bce5e5b83c404ffe2')
        body, address, size, contract, relocs = fixture(default_code=vtail)
        without_tail = contract
        contract = dict(contract, virtual_tail_jumps=[size - 2])
        self.assertEqual(payload.inspect(body, body, address, size, contract, relocs)
                         ['reachable_code_bytes'], size)
        with self.assertRaises(ValueError):
            payload.inspect(body, body, address, size, without_tail, relocs)

        start = size - len(vtail)
        for at, replacement in ((start + 3, b'\x51'), (start + 5, b'\x90'),
                                (size - 1, b'\xe0')):
            wrong, rebound = changed(body, contract, at, replacement)
            with self.subTest(offset=at), self.assertRaisesRegex(ValueError, 'virtual tail'):
                payload.inspect(wrong, wrong, address, size, rebound, relocs)
        wrong, rebound = changed(body, contract, 4, bytes([start + 2 - 5]))
        with self.assertRaisesRegex(ValueError, 'branch escapes code or bypasses'):
            payload.inspect(wrong, wrong, address, size, rebound, relocs)

        # Tenshi control mode virtual slot-58 tail: pop edi; mov ecx, esi; pop esi; add esp, 0x10; jmp eax.
        vtail2 = bytes.fromhex('908b168b42585f8bce5e83c410ffe0')
        body2, address2, size2, contract2, relocs2 = fixture(default_code=vtail2)
        contract2 = dict(contract2, virtual_tail_jumps=[size2 - 2])
        self.assertEqual(payload.inspect(body2, body2, address2, size2, contract2, relocs2)
                         ['reachable_code_bytes'], size2)
        bad2, bad2_contract = changed(body2, contract2, size2 - 3, b'\x14')
        with self.assertRaisesRegex(ValueError, 'virtual tail'):
            payload.inspect(bad2, bad2, address2, size2, bad2_contract, relocs2)

        # Suika restores ESI/EBP/EBX, not EDI/ESI/EBX, before the slot-58 jump.
        body3, address3, size3, contract3, relocs3 = fixture(
            default_code=bytes.fromhex('8b168b42588bce5e5d5b83c404ffe0'))
        contract3 = dict(contract3, virtual_tail_jumps=[size3 - 2])
        self.assertEqual(payload.inspect(body3, body3, address3, size3, contract3, relocs3)
                         ['reachable_code_bytes'], size3)
        bad3, bad3_contract = changed(body3, contract3, size3 - 7, b'\x5f')
        with self.assertRaisesRegex(ValueError, 'virtual tail'):
            payload.inspect(bad3, bad3, address3, size3, bad3_contract, relocs3)

        # Sakuya, Alice and Yuyuko use different saved registers at the same slot-58 tail.
        for tail in ('8b168b42588bce5e5d83c404ffe0',
                     '8b168b42585f8bce5e5d83c404ffe0',
                     '8b168b42585f8bce5e5d5b83c418ffe0'):
            code = bytes.fromhex(tail)
            raw, addr, length, spec, reloc = fixture(default_code=b'\x90' * ((3 - len(code)) % 4) + code)
            spec = dict(spec, virtual_tail_jumps=[length - 2])
            with self.subTest(tail=tail):
                self.assertEqual(payload.inspect(raw, raw, addr, length, spec, reloc)
                                 ['reachable_code_bytes'], length)
                wrong, rebound = changed(raw, spec, length - 3, b'\x08')
                with self.assertRaisesRegex(ValueError, 'virtual tail'):
                    payload.inspect(wrong, wrong, addr, length, rebound, reloc)

    def test_two_tables_and_an_explicit_external_tail(self):
        address, external = 0x401000, 0x402000
        first = dict(alignment_hex='', table_offset=48, table_entries=2,
                     map_offset=56, map_size=2, load_offset=5, jump_offset=12)
        second = dict(alignment_hex='8bff', table_offset=60, table_entries=2,
                      map_offset=68, map_size=2, load_offset=24, jump_offset=31)
        code = (bytes.fromhex('83f801770e0fb690') + struct.pack('<I', address + 56)
                + bytes.fromhex('ff2495') + struct.pack('<I', address + 48)
                + bytes.fromhex('83f90177120fb681') + struct.pack('<I', address + 68)
                + bytes.fromhex('ff2485') + struct.pack('<I', address + 60)
                + bytes.fromhex('c333c0c3e9') + struct.pack('<i', external - address - 47)
                + b'\xc3')
        body = (code + struct.pack('<II', address + 38, address + 39) + b'\x00\x01'
                + bytes.fromhex('8bff') + struct.pack('<II', address + 42, address + 47)
                + b'\x00\x01')
        contract = dict(first, size=len(body), sha256=hashlib.sha256(body).hexdigest(),
                        additional_tables=[second], tail_jumps=[42])
        relocations = [(at, 6, '$SWITCH') for at in (8, 15, 27, 34, 48, 52, 60, 64)]
        relocations.append((43, 20, 'tail'))
        bindings = {'tail': external}
        report = payload.inspect(body, body, address, len(code), contract, relocations, bindings)
        self.assertEqual((report['switch_tables'], report['table_entries']), (2, 4))

        for at in (56, 68):
            modified, _ = changed(body, contract, at, b'\x01')
            with self.subTest(map_offset=at), self.assertRaisesRegex(ValueError, f'{address + at:#010x}'):
                payload.inspect(modified, body, address, len(code), contract, relocations, bindings)
        with self.assertRaisesRegex(ValueError, 'external REL32 binding'):
            payload.inspect(body, body, address, len(code), contract, relocations)
        missing = [r for r in relocations if r[0] != 60]
        with self.assertRaisesRegex(ValueError, 'local DIR32 jump word'):
            payload.inspect(body, body, address, len(code), contract, missing, bindings)

    def test_dense_table_requires_instruction_targets_and_reviewed_alignment(self):
        address = 0x401000
        code = (bytes.fromhex('83f801770bff2485') + struct.pack('<I', address + 20)
                + bytes.fromhex('c38d4900c3'))
        body = code + bytes.fromhex('8d4900') + struct.pack('<II', address + 12, address + 16)
        contract = dict(size=len(body), sha256=hashlib.sha256(body).hexdigest(),
                        alignment_hex='8d4900', table_offset=20, table_entries=2, jump_offset=5)
        relocations = [(at, 6, '$TABLE') for at in (8, 20, 24)]
        report = payload.inspect(body, body, address, len(code), contract, relocations)
        self.assertEqual(report['internal_alignment'], [(13, 16)])
        self.assertEqual(report['index_bytes'], 0)
        for offset, replacement in ((13, bytes.fromhex('939090')), (24, struct.pack('<I', address + 14))):
            modified, modified_contract = changed(body, contract, offset, replacement)
            with self.subTest(offset=offset), self.assertRaises(ValueError):
                payload.inspect(modified, modified, address, len(code), modified_contract, relocations)

    def test_build_comparison_fails_closed_on_payload_failure(self):
        unit = dict(kind='probe', object='build/fixture-switch.obj', functions=[
            dict(address='0x00401000', symbol_base='fixture', switch_payload={})])
        completed = types.SimpleNamespace(returncode=0, stdout=json.dumps({'result': 'exact'}), stderr='')
        with mock.patch.object(build.subprocess, 'run', return_value=completed), \
                mock.patch.object(payload, 'verify', side_effect=ValueError('bad complete payload')) as verify:
            code, reports = build.compare_unit(unit, True)
        verify.assert_called_once()
        self.assertEqual(code, 1)
        self.assertEqual(reports[0]['result'], 'blocked')
        self.assertEqual(reports[0]['failure']['category'], 'comparison.switch_payload')

    def test_text_mode_cannot_report_a_prefix_as_complete(self):
        unit = dict(kind='probe', object='build/fixture-switch.obj', functions=[
            dict(address='0x00401000', symbol_base='fixture', switch_payload={})])
        completed = types.SimpleNamespace(returncode=0, stdout=json.dumps({'result': 'exact'}), stderr='')
        with mock.patch.object(build.subprocess, 'run', return_value=completed), \
                mock.patch.object(payload, 'verify', side_effect=ValueError('metadata differs')), \
                mock.patch('builtins.print') as output:
            code, reports = build.compare_unit(unit, False)
        self.assertEqual((code, reports), (1, []))
        self.assertIn('blocked', output.call_args.args[0])

    def test_prefix_mismatch_is_not_overridden_by_metadata(self):
        unit = dict(kind='probe', object='build/fixture-switch.obj', functions=[
            dict(address='0x00401000', symbol_base='fixture', switch_payload={})])
        completed = types.SimpleNamespace(returncode=1, stdout=json.dumps({'result': 'mismatch'}), stderr='')
        with mock.patch.object(build.subprocess, 'run', return_value=completed), \
                mock.patch.object(payload, 'verify') as verify:
            code, reports = build.compare_unit(unit, True)
        verify.assert_not_called()
        self.assertEqual(code, 1)
        self.assertEqual(reports[0]['result'], 'mismatch')

    def test_build_comparison_retains_successful_full_payload_proof(self):
        unit = dict(kind='probe', object='build/fixture-switch.obj', functions=[
            dict(address='0x00401000', symbol_base='fixture', switch_payload={})])
        completed = types.SimpleNamespace(returncode=0, stdout=json.dumps({'result': 'exact'}), stderr='')
        proof = {'canonical_payload_sha256': 'a' * 64, 'payload_size': 42}
        with mock.patch.object(build.subprocess, 'run', return_value=completed), \
                mock.patch.object(payload, 'verify', return_value=proof):
            code, reports = build.compare_unit(unit, True)
        self.assertEqual(code, 0)
        self.assertEqual(reports[0]['validated_switch_payload'], proof)

    def test_conditional_jump_in_register_bound_span_defers_to_cfg_proof(self):
        address = 0x401000
        # mov edi, 1 (5B @0); test ecx, ecx (2B @5); jne +2 -> @9 (2B @7);
        # nop (1B @9); nop (1B @10); cmp eax, edi (2B @11); ja +7 -> @22 (2B @13);
        # jmp dword ptr [eax*4 + table@24] (7B @15); ret (1B @22); ret (1B @23)
        code = (
            bytes.fromhex('bf0100000085c9750290903bc77707ff2485')
            + struct.pack('<I', address + 24)
            + bytes.fromhex('c3c3')
        )
        body = code + struct.pack('<II', address + 22, address + 23)
        contract = dict(
            size=len(body),
            sha256=hashlib.sha256(body).hexdigest(),
            alignment_hex='',
            table_offset=24,
            table_entries=2,
            jump_offset=15,
        )
        relocations = [(at, 6, '$TABLE') for at in (18, 24, 28)]
        report = payload.inspect(body, body, address, len(code), contract, relocations)
        self.assertEqual((report['switch_tables'], report['table_entries']), (1, 2))

        # Negative: conditional branch inside the span overwrites edi on one
        # path, so the CFG reaching-constant proof must fail closed.
        # mov edi, 1 (@0); test ecx, ecx (@5); jne +1 -> @10 (@7);
        # inc edi (1B @9); nop (1B @10); cmp eax, edi (@11); ja +7 (@13); jmp (@15)
        bad_code = (
            bytes.fromhex('bf0100000085c9750147903bc77707ff2485')
            + struct.pack('<I', address + 24)
            + bytes.fromhex('c3c3')
        )
        bad_body = bad_code + struct.pack('<II', address + 22, address + 23)
        bad_contract = dict(contract, sha256=hashlib.sha256(bad_body).hexdigest())
        with self.assertRaisesRegex(ValueError, 'reaching constant'):
            payload.inspect(bad_body, bad_body, address, len(bad_code), bad_contract, relocations)

    def test_scheduled_nonvolatile_immediates_between_selector_load_and_dispatch(self):
        # Yuyuko high switch schedules mov edi, 3; mov bl, 0xff between movzx and jmp.
        address = 0x401000
        prefix = bytes.fromhex('bf03000000 b3ff')
        load = 5
        jump = load + 7 + len(prefix)
        case0, case1, default = jump + 7, jump + 10, jump + 16
        code_size = default + 3
        table, index = code_size + 2, code_size + 10
        body = (bytes.fromhex('83f801 77') + bytes([default - load])
                + bytes.fromhex('0fb680') + struct.pack('<I', address + index)
                + prefix
                + bytes.fromhex('ff2485') + struct.pack('<I', address + table)
                + bytes.fromhex('31c0c3 b801000000c3 31c0c3 8bff')
                + struct.pack('<II', address + case0, address + case1) + b'\x00\x01')
        contract = dict(size=len(body), sha256=hashlib.sha256(body).hexdigest(),
                        alignment_hex='8bff', table_offset=table, table_entries=2,
                        map_offset=index, map_size=2, load_offset=load, jump_offset=jump)
        relocs = [(load + 3, 6, '$MAP'), (jump + 3, 6, '$TABLE'),
                  (table, 6, '$CASE0'), (table + 4, 6, '$CASE1')]
        report = payload.inspect(body, body, address, code_size, contract, relocs)
        self.assertEqual(report['reachable_code_bytes'], code_size)

        # Negative: clobbering selector index (mov al, 0xff), writing volatile reg
        # (mov eax, 3), or non-immediate mov (mov edi, eax) must fail closed.
        for bad_prefix in ('b803000000 b3ff', 'bf03000000 b0ff', '8bf8909090 b3ff'):
            bad, bad_contract = changed(body, contract, load + 7, bytes.fromhex(bad_prefix))
            with self.subTest(bad_prefix=bad_prefix), self.assertRaisesRegex(
                    ValueError, 'unsupported instruction between switch selector load and dispatch'):
                payload.inspect(bad, bad, address, code_size, bad_contract, relocs)

    def test_scheduled_mov_edi_60_between_bound_and_guard(self):
        # Remilia action720 schedules mov edi, 60 between cmp eax, 3 and ja.
        address = 0x401000
        # cmp eax, 1 (3B @0); mov edi, 60 (5B @3); ja +7 -> @17 (2B @8);
        # jmp dword ptr [eax*4 + table@20] (7B @10); ret (@17); ret (@18); nop (@19)
        code = (
            bytes.fromhex('83f801 bf3c000000 7707 ff2485')
            + struct.pack('<I', address + 20)
            + bytes.fromhex('c3c3')
        )
        body = code + b'\x90' + struct.pack('<II', address + 17, address + 18)
        contract = dict(
            size=len(body),
            sha256=hashlib.sha256(body).hexdigest(),
            alignment_hex='90',
            table_offset=20,
            table_entries=2,
            jump_offset=10,
        )
        relocs = [(13, 6, '$TABLE'), (20, 6, '$CASE0'), (24, 6, '$CASE1')]
        report = payload.inspect(body, body, address, len(code), contract, relocs)
        self.assertEqual(report['reachable_code_bytes'], len(code))

        # Negative: unallowlisted immediate (mov edi, 61) or flag-altering/selector overwrite must fail closed.
        for bad_mid in ('bf3d000000', 'b83c000000'):
            bad, bad_contract = changed(body, contract, 3, bytes.fromhex(bad_mid))
            with self.subTest(bad_mid=bad_mid), self.assertRaisesRegex(
                    ValueError, 'unsupported instruction between compact-switch bound and guard'):
                payload.inspect(bad, bad, address, len(code), bad_contract, relocs)

    def test_scheduled_ebp_save_and_cpu_constants_between_bound_and_guard(self):
        # Alice CPU policy schedules push ebp; mov ebp, 2; mov edi, 0x190; mov edx, 0x320 between cmp and ja.
        compare = bytes.fromhex('83f801 55 bd02000000 bf90010000 ba20030000')
        body, address, size, contract, relocs = fixture(compare=compare)
        payload.inspect(body, body, address, size, contract, relocs)
        # Marisa CPU policy schedules mov edi, 2; push ebp; mov ecx, 0x190; lea ebp, [edi+0x1e]; mov edx, 0x258.
        marisa_cmp = bytes.fromhex('90 83f801 bf02000000 55 b990010000 8d6f1e ba58020000')
        b2, a2, s2, c2, r2 = fixture(compare=marisa_cmp)
        payload.inspect(b2, b2, a2, s2, c2, r2)
        # Default/Aya CPU policy schedules mov ecx, 2; push ebp; mov edi, 0xc8; lea ebp, [ecx+0x1e]; mov edx, 0x190.
        default_cmp = bytes.fromhex('90 83f801 b902000000 55 bfc8000000 8d691e ba90010000')
        b3, a3, s3, c3, r3 = fixture(compare=default_cmp)
        payload.inspect(b3, b3, a3, s3, c3, r3)
        # Reimu object869 (1) and Yukari object854 (2) schedule mov ebx, imm between cmp and ja.
        reimu_cmp = bytes.fromhex('909090 83f801 bb01000000')
        b4, a4, s4, c4, r4 = fixture(compare=reimu_cmp)
        payload.inspect(b4, b4, a4, s4, c4, r4)
        bad_ebx, updated_ebx = changed(b4, c4, 6, bytes.fromhex('bb03000000'))
        with self.assertRaisesRegex(ValueError, 'unsupported instruction between compact-switch bound and guard'):
            payload.inspect(bad_ebx, bad_ebx, a4, s4, updated_ebx, r4)
        # Negative: unallowlisted push/mov immediate or selector overwrite must fail closed.
        for offset, replacement in ((3, b'\x50'), (4, bytes.fromhex('bd03000000')), (9, bytes.fromhex('bf91010000'))):
            bad, updated = changed(body, contract, offset, replacement)
            with self.subTest(offset=offset), self.assertRaisesRegex(
                    ValueError, 'unsupported instruction between compact-switch bound and guard'):
                payload.inspect(bad, bad, address, size, updated, relocs)
        bad_ecx, updated_ecx = changed(b2, c2, 10, bytes.fromhex('b991010000'))
        with self.assertRaisesRegex(ValueError, 'unsupported instruction between compact-switch bound and guard'):
            payload.inspect(bad_ecx, bad_ecx, a2, s2, updated_ecx, r2)

    def test_scheduled_absolute_double_loads_around_compact_switch_lookup(self):
        # Default/Aya CPU policy hoists fld qword ptr [disp32] before and after movzx.
        address = 0x401000
        # cmp eax, 1 (3B @0); ja +20 -> @25 (2B @3);
        # fld qword ptr [0x6c3418] (6B @5); movzx edx, byte ptr [eax+index] (7B @11);
        # fld qword ptr [0x6c0e98] (6B @18); jmp dword ptr [edx*4+table] (7B @24);
        # Wait: ja from @5 -> @31 is +26 (0x1a).
        load = 11
        jump = 24
        case0, case1, default = 31, 34, 40
        code_size = 43
        table, index = 44, 52
        body = (bytes.fromhex('83f801 7723 dd0518346c00')
                + b'\x0f\xb6\x90' + struct.pack('<I', address + index)
                + bytes.fromhex('dd05980e6c00')
                + b'\xff\x24\x95' + struct.pack('<I', address + table)
                + b'\x31\xc0\xc3' + b'\xb8\x01\x00\x00\x00\xc3'
                + b'\x31\xc0\xc3' + b'\x90'
                + struct.pack('<II', address + case0, address + case1) + b'\x00\x01')
        contract = dict(size=len(body), sha256=hashlib.sha256(body).hexdigest(),
                        alignment_hex='90', table_offset=table, table_entries=2,
                        map_offset=index, map_size=2, load_offset=load, jump_offset=jump)
        relocs = [(load + 3, 6, '$MAP'), (jump + 3, 6, '$TABLE'),
                  (table, 6, '$CASE0'), (table + 4, 6, '$CASE1')]
        report = payload.inspect(body, body, address, code_size, contract, relocs)
        self.assertEqual(report['reachable_code_bytes'], code_size)
        # Negative: single-precision fld dword ptr [disp32] (d9 05) or memory-indexed fld must fail closed.
        bad, bad_contract = changed(body, contract, 18, bytes.fromhex('d905980e6c00'))
        with self.assertRaisesRegex(ValueError, 'unsupported instruction between switch selector load and dispatch'):
            payload.inspect(bad, bad, address, code_size, bad_contract, relocs)

    def test_scheduled_lea_ebx_from_ebp_and_volatile_edx_bound(self):
        # Tenshi object848 schedules lea ebx, [ebp+2] between cmp eax, edi and ja.
        lea_cmp = bytes.fromhex('90 bf01000000 3bc7 8d5d02')
        body, address, size, contract, relocs = fixture(compare=lea_cmp)
        payload.inspect(body, body, address, size, contract, relocs)
        # Negative: lea writing selector eax (8d 45 02) or using non-ebp base (8d 58 02) must fail closed.
        for bad_lea in ('8d4502', '8d5802'):
            bad, updated = changed(body, contract, 8, bytes.fromhex(bad_lea))
            with self.subTest(bad_lea=bad_lea), self.assertRaisesRegex(
                    ValueError, 'unsupported instruction between compact-switch bound and guard'):
                payload.inspect(bad, bad, address, size, updated, relocs)

        # Tenshi object851 reuses volatile edx=bound across an intervening branch.
        address = 0x401000
        code = (
            bytes.fromhex('ba01000000 85c9 740c 3bc2 7708 ff2485')
            + struct.pack('<I', address + 24)
            + bytes.fromhex('c3c3')
        )
        body2 = code + bytes.fromhex('8bff') + struct.pack('<II', address + 20, address + 21)
        contract2 = dict(
            size=len(body2),
            sha256=hashlib.sha256(body2).hexdigest(),
            alignment_hex='8bff',
            table_offset=24,
            table_entries=2,
            jump_offset=13,
        )
        relocs2 = [(16, 6, '$TABLE'), (24, 6, '$CASE0'), (28, 6, '$CASE1')]
        report2 = payload.inspect(body2, body2, address, len(code), contract2, relocs2)
        self.assertEqual(report2['reachable_code_bytes'], len(code))

        # Negative: out-of-span CALL clobbers volatile edx before cmp eax, edx.
        # @0: ba 01 00 00 00 (5B); @5: e8 00 10 00 00 (call +0x1000, 5B);
        # @10: 3b c2 (2B); @12: 77 08 (ja @22, 2B); @14: ff 24 85 <table@24> (7B);
        # @21: c3 (1B); @22: c3 (1B); @23: 90 (1B align)
        code_clobber = (
            bytes.fromhex('ba01000000 e800100000 3bc2 7708 ff2485')
            + struct.pack('<I', address + 24)
            + bytes.fromhex('c3c3')
        )
        body3 = code_clobber + b'\x90' + struct.pack('<II', address + 21, address + 22)
        contract3 = dict(
            size=len(body3),
            sha256=hashlib.sha256(body3).hexdigest(),
            alignment_hex='90',
            table_offset=24,
            table_entries=2,
            jump_offset=14,
        )
        relocs3 = [(17, 6, '$TABLE'), (24, 6, '$CASE0'), (28, 6, '$CASE1')]
        with self.assertRaisesRegex(ValueError, 'compact switch register bound lacks a reaching constant'):
            payload.inspect(body3, body3, address, len(code_clobber), contract3, relocs3)

        # Patchouli object821 schedules flag-preserving `lea ebx, [edi - 4]` between `cmp` and `ja`.
        code_lea = (
            bytes.fromhex('83f801 8d5ffc 7708 ff2485')
            + struct.pack('<I', address + 20)
            + bytes.fromhex('c3c3')
        )
        body4 = code_lea + bytes.fromhex('8d4900') + struct.pack('<II', address + 15, address + 16)
        contract4 = dict(
            size=len(body4),
            sha256=hashlib.sha256(body4).hexdigest(),
            alignment_hex='8d4900',
            table_offset=20,
            table_entries=2,
            jump_offset=8,
        )
        relocs4 = [(11, 6, '$TABLE'), (20, 6, '$CASE0'), (24, 6, '$CASE1')]
        report4 = payload.inspect(body4, body4, address, len(code_lea), contract4, relocs4)
        self.assertEqual(report4['reachable_code_bytes'], len(code_lea))

        # Negative: `lea eax, [edi - 4]` clobbers selector eax between `cmp` and `ja`.
        code_lea_bad = (
            bytes.fromhex('83f801 8d47fc 7708 ff2485')
            + struct.pack('<I', address + 20)
            + bytes.fromhex('c3c3')
        )
        body5 = code_lea_bad + bytes.fromhex('8d4900') + struct.pack('<II', address + 15, address + 16)
        contract5 = dict(
            size=len(body5),
            sha256=hashlib.sha256(body5).hexdigest(),
            alignment_hex='8d4900',
            table_offset=20,
            table_entries=2,
            jump_offset=8,
        )
        with self.assertRaisesRegex(ValueError, 'unsupported instruction between compact-switch bound and guard'):
            payload.inspect(body5, body5, address, len(code_lea_bad), contract5, relocs4)

        # Suika object930 schedules flag-preserving `movzx ecx, word ptr [esi + 0x366]` between `cmp` and `ja`.
        # @0: 83 f8 01 (3B); @3: 0f b7 8e 66 03 00 00 (7B); @10: 77 08 (ja @20, 2B);
        # @12: ff 24 85 <table@24> (7B); @19: c3 (1B); @20: c3 (1B); @21: 8d 49 00 (3B align)
        code_movzx = (
            bytes.fromhex('83f801 0fb78e66030000 7708 ff2485')
            + struct.pack('<I', address + 24)
            + bytes.fromhex('c3c3')
        )
        body6 = code_movzx + bytes.fromhex('8d4900') + struct.pack('<II', address + 19, address + 20)
        contract6 = dict(
            size=len(body6),
            sha256=hashlib.sha256(body6).hexdigest(),
            alignment_hex='8d4900',
            table_offset=24,
            table_entries=2,
            jump_offset=12,
        )
        relocs6 = [(15, 6, '$TABLE'), (24, 6, '$CASE0'), (28, 6, '$CASE1')]
        report6 = payload.inspect(body6, body6, address, len(code_movzx), contract6, relocs6)
        self.assertEqual(report6['reachable_code_bytes'], len(code_movzx))

        # Negative: `movzx eax, word ptr [esi + 0x366]` (0f b7 86) clobbers selector eax between `cmp` and `ja`.
        code_movzx_bad = (
            bytes.fromhex('83f801 0fb78666030000 7708 ff2485')
            + struct.pack('<I', address + 24)
            + bytes.fromhex('c3c3')
        )
        body7 = code_movzx_bad + bytes.fromhex('8d4900') + struct.pack('<II', address + 19, address + 20)
        contract7 = dict(
            size=len(body7),
            sha256=hashlib.sha256(body7).hexdigest(),
            alignment_hex='8d4900',
            table_offset=24,
            table_entries=2,
            jump_offset=12,
        )
        with self.assertRaisesRegex(ValueError, 'unsupported instruction between compact-switch bound and guard'):
            payload.inspect(body7, body7, address, len(code_movzx_bad), contract7, relocs6)

    def test_compact_switch_allows_index_map_wider_than_256_entries(self):
        # EffectObject_update_state has a 63-entry jump table indexed by a 300-byte map (case span 0..299).
        address = 0x401000
        map_size = 300
        # @0: cmp eax, 299 (3d 2b 01 00 00, 5B); @5: ja default@29 (77 16, 2B);
        # @7: movzx edx, byte ptr [eax + map] (0f b6 90 <map>, 7B);
        # @14: jmp dword ptr [edx*4 + table] (ff 24 95 <table>, 7B);
        # @21: xor eax,eax; ret (3B); @24: mov eax,1; ret (6B -> @30); Wait: ja @5+2+0x17 = @30!
        # Let's place default at @30, code_size = 33, alignment = '90' (1B -> table @34? wait 33+1=34).
        # Let's keep 4-byte alignment: @21: 31 c0 c3 (3B); @24: b8 01 00 00 00 c3 (6B); @30: 31 c0 c3 (3B) -> code_size=33, align 3B '8d4900' -> table@36.
        load = 7
        jump = 14
        case0, case1, default = 21, 24, 30
        code_size = 33
        table = 36
        index = table + 8
        index_bytes = b'\x00' + b'\x01' * (map_size - 1)
        body = (
            b'\x3d' + struct.pack('<I', map_size - 1)
            + b'\x77' + bytes([default - load])
            + b'\x0f\xb6\x90' + struct.pack('<I', address + index)
            + b'\xff\x24\x95' + struct.pack('<I', address + table)
            + b'\x31\xc0\xc3' + b'\xb8\x01\x00\x00\x00\xc3' + b'\x31\xc0\xc3'
            + bytes.fromhex('8d4900')
            + struct.pack('<II', address + case0, address + case1)
            + index_bytes
        )
        contract = dict(
            size=len(body),
            sha256=hashlib.sha256(body).hexdigest(),
            alignment_hex='8d4900',
            table_offset=table,
            table_entries=2,
            map_offset=index,
            map_size=map_size,
            load_offset=load,
            jump_offset=jump,
        )
        relocs = [(load + 3, 6, '$MAP'), (jump + 3, 6, '$TABLE'),
                  (table, 6, '$CASE0'), (table + 4, 6, '$CASE1')]
        report = payload.inspect(body, body, address, code_size, contract, relocs)
        self.assertEqual(report['reachable_code_bytes'], code_size)
        self.assertEqual(report['payload_size'], len(body))

        # Negative: bound mismatch (298 instead of 299) and table_entries > 256 still fail.
        bad_body, bad_contract = changed(body, contract, 1, struct.pack('<I', map_size - 2))
        with self.assertRaisesRegex(ValueError, 'bound/index/default disagree'):
            payload.inspect(bad_body, bad_body, address, code_size, bad_contract, relocs)
        with self.assertRaisesRegex(ValueError, 'overlapping/unaccounted'):
            payload.validate_contract(dict(contract, map_size=65537), code_size)

    def test_compact_switch_allows_push_esi_and_mov_esi_ecx_between_bound_and_guard(self):
        # Yukari_handle_event_bridge schedules `push esi; mov esi, ecx` between CMP and JA.
        address = 0x401000
        # @0: cmp eax, 1 (83 f8 01, 3B); @3: push esi (56, 1B); @4: mov esi, ecx (8b f1, 2B);
        # @6: ja default@24 (77 10, 2B); @8: jmp dword ptr [eax*4 + table] (ff 24 85 <table>, 7B);
        # @15: pop esi; xor eax,eax; ret (4B); @19: pop esi; mov al,1; ret (4B -> @23? 5e b0 01 c3 = 4B, wait 15+4=19, 19+4=23);
        # @23: pop esi; xor eax,eax; ret (4B -> @27); align 1B '90' -> table@28.
        jump = 8
        case0, case1, default = 15, 19, 23
        code_size = 27
        table = 28
        body = (
            b'\x83\xf8\x01'
            + b'\x56\x8b\xf1'
            + b'\x77' + bytes([default - jump])
            + b'\xff\x24\x85' + struct.pack('<I', address + table)
            + b'\x5e\x31\xc0\xc3'
            + b'\x5e\xb0\x01\xc3'
            + b'\x5e\x31\xc0\xc3'
            + b'\x90'
            + struct.pack('<II', address + case0, address + case1)
        )
        contract = dict(
            size=len(body),
            sha256=hashlib.sha256(body).hexdigest(),
            alignment_hex='90',
            table_offset=table,
            table_entries=2,
            jump_offset=jump,
        )
        relocs = [(jump + 3, 6, '$TABLE'), (table, 6, '$CASE0'), (table + 4, 6, '$CASE1')]
        report = payload.inspect(body, body, address, code_size, contract, relocs)
        self.assertEqual(report['reachable_code_bytes'], code_size)

        # Negative: `mov esi, eax` (not ecx) is rejected.
        bad_body, bad_contract = changed(body, contract, 4, b'\x8b\xf0')
        with self.assertRaisesRegex(ValueError, 'unsupported instruction between compact-switch bound and guard'):
            payload.inspect(bad_body, bad_body, address, code_size, bad_contract, relocs)

    def test_match_setup_switch_can_restore_esi_before_the_range_guard(self):
        address = 0x401000
        jump, table, code_size = 7, 24, 23
        body = (
            b'\x56\x83\xf9\x01\x5e\x77\x0d'
            + b'\xff\x24\x8d' + struct.pack('<I', address + table)
            + b'\x31\xc0\xc3\xb0\x01\xc3\x31\xc0\xc3\x90'
            + struct.pack('<II', address + 14, address + 17)
        )
        contract = dict(size=len(body), sha256=hashlib.sha256(body).hexdigest(),
                        alignment_hex='90', table_offset=table, table_entries=2,
                        jump_offset=jump)
        relocs = [(jump + 3, 6, '$TABLE'), (table, 6, '$CASE0'), (table + 4, 6, '$CASE1')]
        report = payload.inspect(body, body, address, code_size, contract, relocs)
        self.assertEqual(report['reachable_code_bytes'], code_size)

        bad_body, bad_contract = changed(body, contract, 4, b'\x59')  # pop ecx overwrites the selector.
        with self.assertRaisesRegex(ValueError, 'unsupported instruction between compact-switch bound and guard'):
            payload.inspect(bad_body, bad_body, address, code_size, bad_contract, relocs)


if __name__ == '__main__':
    unittest.main()
