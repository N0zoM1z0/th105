#!/usr/bin/env python3
"""List the target instructions that reference data addresses.

Reads the hash-verified resources/th105.exe, disassembles every function in
config/functions.csv and prints each instruction whose memory operand or
immediate falls in [ADDRESS, ADDRESS+SIZE). Each line gives the function,
its ledger name and source, whether the access reads or writes, and its width:
the producer/consumer packet a semantic batch names a field from.

usage: scripts/repo-python scripts/semantic/target_xrefs.py 0x006FA880[:4] ...
"""
from __future__ import annotations

import argparse
import csv
import importlib.util
from pathlib import Path
import sys

import capstone
from capstone import x86

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'scripts'))


def target():
    spec = importlib.util.spec_from_file_location('th105_compare', ROOT / 'scripts/compare-function.py')
    module = importlib.util.module_from_spec(spec)
    sys.modules[spec.name] = module
    spec.loader.exec_module(module)
    module.verify_target()
    return module


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('ranges', nargs='+', help='ADDRESS or ADDRESS:SIZE (default size 4)')
    args = parser.parse_args()
    ranges = []
    for text in args.ranges:
        address, _, size = text.partition(':')
        ranges.append((int(address, 16), int(size or '4', 0)))
    compare = target()
    rows = list(csv.DictReader((ROOT / 'config/functions.csv').open(newline='')))
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True
    for row in rows:
        start, size = int(row['address'], 16), int(row['size'])
        code = compare.target_bytes(start, size)
        for insn in md.disasm(code, start):
            hits = []
            for op in insn.operands:
                value = None
                if op.type == x86.X86_OP_MEM and op.mem.base == 0:
                    value, kind = op.mem.disp & 0xffffffff, 'mem'
                elif op.type == x86.X86_OP_IMM:
                    value, kind = op.imm & 0xffffffff, 'addr'
                if value is None:
                    continue
                for base, extent in ranges:
                    if base <= value < base + extent:
                        hits.append((base, value - base, kind, op))
            for base, offset, kind, op in hits:
                if kind == 'addr':
                    access = 'address'
                else:
                    first = insn.operands[0]
                    writes = first.type == x86.X86_OP_MEM and first.mem.disp == op.mem.disp and \
                        insn.mnemonic not in ('cmp', 'test', 'push') and not insn.mnemonic.startswith(('fld', 'fild', 'fcom'))
                    access = ('write' if writes or insn.mnemonic.startswith(('fst', 'fist')) else 'read') + f'{op.size * 8}'
                print(f'{base:#010x}+{offset:#x}\t{access:8}\t{insn.address:#010x}\t{row["address"]} '
                      f'{row["proposed_name"] or row["current_name"]}\t{row["source_file"]}\t'
                      f'{insn.mnemonic} {insn.op_str}')
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
