#!/usr/bin/env python3
"""Replay the two fixed-slot vector cleanup graphs after their COFF comparison."""
import json
from pathlib import Path
import struct
import sys

from coff_exception_rtti import Reader
from linked_logic_error_origins import digest, require
from linked_pe import comparator
from workflow_manifest import load_manifest

UNIT = 'vc8-fixed-slot-vector-assign-origin'
REGIONS = {
    '0x0042C0D0': (0x6B7D60, 45, 0x6DDF34, 148, '__unwindfunclet', 4, '__catchsym', 8),
    '0x0042C3F0': (0x6B7D90, 48, 0x6DDFC8, 44, '__unwindfunclet', 0, '__unwindtable', None),
}
CALLEES = {'??1FixedSlotEnvelope@th105@@QAE@XZ': 0x429480,
           '@__security_check_cookie@4': 0x689D25, '___CxxFrameHandler3': 0x6899E7}


def replay(reader, address, symbol, read):
    handler, hs, metadata, ms, head, h_index, table, t_index = REGIONS[address]
    # These are the first symbols of the emitted executable and xdata sections.
    h = f'{head}${symbol}${h_index}'
    t = f'{table}${symbol}' + ('' if t_index is None else f'${t_index}')
    bases = {reader.symbol(symbol).section_number: int(address, 0),
             reader.symbol(h).section_number: handler,
             reader.symbol(t).section_number: metadata}
    reports = []
    for name, va, size, section in [(h, handler, hs, '.text$x'), (t, metadata, ms, '.xdata$x')]:
        sec = reader.section(name)
        require(reader.symbol(name).value == 0 and sec.name == section and sec.raw_size == size,
                f'{address}: {section} extent differs')
        body = bytearray(reader.raw(name, size))
        refs = reader.refs(name, size)
        require(len(refs) == sec.reloc_count, f'{address}: relocation escaped {section}')
        for off, kind, sym in refs:
            require(body[off:off + 4] == bytes(4), f'{address}: nonzero addend in {section}')
            if kind == 6:
                require(sym.endswith(symbol) or symbol + '$' in sym, f'{address}: foreign EH symbol')
                owned = reader.symbol(sym)
                struct.pack_into('<I', body, off, bases[owned.section_number] + owned.value)
            else:
                require(kind == 20 and body[off - 1] in (0xE8, 0xE9), f'{address}: invalid EH branch')
                struct.pack_into('<i', body, off, CALLEES[sym] - (va + off + 4))
        require(body == read(va, size), f'{address}: {section} bytes differ')
        reports.append(dict(address=hex(va), size=size, sha256=digest(body), relocations=refs))
    return reports


def main():
    report = json.loads(Path(sys.argv[1]).read_text())
    c = comparator()
    unit = load_manifest()['units'][UNIT]
    obj = Path(unit['object'])
    target_sha = c.verify_target()
    object_sha = digest(obj.read_bytes())
    require(report['result'] == 'ok' and report['build']['unit'] == UNIT and
            report['build']['target_sha256'] == target_sha and report['build']['object_sha256'] == object_sha and
            {f['address'] for f in report['comparisons'] if f['result'] == 'exact'} == set(REGIONS),
            'need a successful comparison of the current fixed-slot vector object')
    reader = Reader(obj)
    regions = {f['address']: replay(reader, f['address'], f['symbol_base'], c.target_bytes)
               for f in unit['functions']}
    print(json.dumps(dict(target_sha256=target_sha, object_sha256=object_sha, regions=regions), indent=2))


if __name__ == '__main__':
    main()
