"""Link COFF objects into new sections behind the last one of an executable."""
from dataclasses import dataclass, field
import struct

ABSOLUTE, DIR32, DIR32NB, SECTION, SECREL, REL32 = 0, 6, 7, 10, 11, 20
CODE, INITIALIZED, UNINITIALIZED, REMOVE, COMDAT = 0x20, 0x40, 0x80, 0x800, 0x1000
DROPPED = ('.debug', '.drectve', '.sxdata')


@dataclass
class Section:
    name: str
    flags: int
    data: bytes
    size: int
    align: int
    relocations: list
    comdat: str = None  # the symbol that identifies a COMDAT section
    parent: int = None  # an associative section lives with this one
    address: int = 0
    used: bool = False


@dataclass
class Object:
    name: str
    sections: list = field(default_factory=list)
    symbols: dict = field(default_factory=dict)  # index: (name, value, section, external)


def read_object(path):
    data = path.read_bytes()
    _, count, _, table, symbols, optional, _ = struct.unpack_from('<HHIIIHH', data)
    strings = table + 18 * symbols

    def text(raw):
        if raw[:4] == b'\0\0\0\0':
            at = strings + struct.unpack('<I', raw[4:])[0]
            return data[at:data.index(b'\0', at)].decode('latin1')
        raw = raw.rstrip(b'\0')
        if raw[:1] == b'/':
            at = strings + int(raw[1:])
            return data[at:data.index(b'\0', at)].decode('latin1')
        return raw.decode('latin1')

    result = Object(path.stem)
    for i in range(count):
        head = 20 + optional + 40 * i
        _, _, size, raw, fixes, _, fix_count, _, flags = struct.unpack_from('<6IHHI', data, head + 8)
        if flags & 0x01000000:
            fix_count, = struct.unpack_from('<I', data, fixes)
        relocations = [struct.unpack_from('<IIH', data, fixes + 10 * k) for k in range(fix_count)]
        result.sections.append(Section(
            text(data[head:head + 8]), flags, b'' if flags & UNINITIALIZED else data[raw:raw + size], size,
            1 << max(0, (flags >> 20 & 15) - 1), relocations))
    i, pending = 0, {}
    while i < symbols:
        at = table + 18 * i
        name = text(data[at:at + 8])
        value, number, _, storage, extra = struct.unpack_from('<IhHBB', data, at + 8)
        result.symbols[i] = name, value, number, storage
        if storage == 3 and extra and value == 0 and number > 0:  # a section definition
            section = result.sections[number - 1]
            if section.flags & COMDAT:
                associate, kind = struct.unpack_from('<HB', data, at + 18 + 12)
                if kind == 5:
                    section.parent = associate - 1
                else:
                    pending[number] = True
        elif number in pending and storage in (2, 3):
            result.sections[number - 1].comdat = name
            del pending[number]
        i += 1 + extra
    return result


class Linker:
    def __init__(self, base, externals):
        self.base, self.externals = base, externals
        self.objects, self.defined, self.common = [], {}, {}
        self.missing = {}

    def add(self, path):
        item = read_object(path)
        self.objects.append(item)
        for name, value, number, storage in item.symbols.values():
            if storage != 2:
                continue
            if number == 0 and value:
                self.common[name] = max(value, self.common.get(name, 0))
            elif number > 0 and not item.sections[number - 1].name.startswith(DROPPED):
                old = self.defined.get(name)
                if old is None:
                    self.defined[name] = item, number - 1, value
                elif not item.sections[number - 1].flags & COMDAT:
                    raise SystemExit(f'{name} is in {old[0].name} and {item.name}')

    def target(self, item, index):
        """(object, section index, offset) of a symbol, or an address."""
        name, value, number, storage = item.symbols[index]
        if storage == 2 and name in self.externals:
            return self.externals[name]
        if number > 0:
            if storage == 2:
                return self.defined[name]
            return item, number - 1, value
        if number == -1:
            return value
        if name in self.defined:
            return self.defined[name]
        if storage == 105 or name in self.common:
            return name
        self.missing.setdefault(name, item.name)
        return 0

    def link(self, roots):
        """Keep what the roots reach, give it addresses and return {name: bytes}."""
        queue = [self.defined[name][:2] for name in roots]
        for item in self.objects:  # initializers of globals
            queue += [(item, i) for i, s in enumerate(item.sections) if s.name.startswith('.CRT$X')]
        children = {}
        for item in self.objects:
            for i, section in enumerate(item.sections):
                if section.parent is not None and not section.name.startswith(DROPPED):
                    children.setdefault((id(item), section.parent), []).append((item, i))
        kept, commons = [], set()
        while queue:
            item, index = queue.pop()
            section = item.sections[index]
            if section.used or section.name.startswith(DROPPED):
                continue
            section.used = True
            kept.append((item, index))
            queue += children.get((id(item), index), [])
            for _, symbol, _ in section.relocations:
                to = self.target(item, symbol)
                if isinstance(to, tuple):
                    queue.append(to[:2])
                elif isinstance(to, str):
                    commons.add(to)
        if self.missing:
            raise SystemExit('not in the objects or the symbol table:\n' + '\n'.join(
                f'  {name}  ({user})' for name, user in sorted(self.missing.items())))

        def group(section):
            if section.flags & CODE:
                return '.ptext'
            if section.flags & UNINITIALIZED:
                return '.pbss'
            return '.pdata' if section.flags & 0x80000000 else '.prdata'

        order = {name: i for i, name in enumerate(item.name for item in self.objects)}
        at, output, places = self.base, {}, {}
        for name in ('.ptext', '.prdata', '.pdata', '.pbss'):
            at = at + 0xFFF & ~0xFFF
            places[name] = at
            members = [(item, i) for item, i in kept if group(item.sections[i]) == name]
            members.sort(key=lambda pair: (pair[0].sections[pair[1]].name.startswith('.CRT'),
                                           order[pair[0].name], pair[1]))
            for item, i in members:
                section = item.sections[i]
                at = at + section.align - 1 & -section.align
                section.address = at
                at += section.size
            if name == '.pbss':
                self.common_places = {}
                for symbol in sorted(commons):
                    at = at + 15 & ~15
                    self.common_places[symbol] = at
                    at += self.common.get(symbol, 4)
            output[name] = bytearray(at - places[name])
        for item, i in kept:  # every address is known only now
            section, name = item.sections[i], group(item.sections[i])
            if name != '.pbss':
                start = section.address - places[name]
                output[name][start:start + section.size] = self.relocate(item, section)
        self.places, self.end = places, at
        self.initializers = [
            struct.unpack_from('<I', output[group(s)], s.address - places[group(s)])[0]
            for s in sorted((item.sections[i] for item, i in kept), key=lambda s: s.address)
            if s.name.startswith('.CRT$X') and s.size == 4]
        return output

    def address(self, to):
        if isinstance(to, tuple):
            return to[0].sections[to[1]].address + to[2]
        if isinstance(to, str):
            return self.common_places[to]
        return to

    def relocate(self, item, section):
        data = bytearray(section.data)
        for at, symbol, kind in section.relocations:
            if kind == ABSOLUTE:
                continue
            value = self.address(self.target(item, symbol))
            old, = struct.unpack_from('<I', data, at)
            if kind == DIR32:
                value += old
            elif kind == REL32:
                value += old - (section.address + at + 4)
            else:
                raise SystemExit(f'{item.name} {section.name}: relocation type {kind}')
            struct.pack_into('<I', data, at, value & 0xFFFFFFFF)
        return data

    def symbol(self, name):
        return self.address(self.defined[name])

    def plain(self, name):
        """The address of the only function or variable with this plain name."""
        found = [item for item in self.defined if item.startswith(f'?{name}@')]
        if len(found) != 1:
            raise SystemExit(f'{name}: {found}')
        return self.symbol(found[0])


class Image:
    """An executable whose file offsets are found by address."""
    def __init__(self, data):
        self.data = bytearray(data)
        self.pe, = struct.unpack_from('<I', data, 60)
        self.count, = struct.unpack_from('<H', data, self.pe + 6)
        self.table = self.pe + 24 + struct.unpack_from('<H', data, self.pe + 20)[0]
        self.base, = struct.unpack_from('<I', data, self.pe + 52)

    def rows(self):
        return [struct.unpack_from('<4I', self.data, self.table + 40 * i + 8) for i in range(self.count)]

    def offset(self, address):
        for size, start, raw, place in self.rows():
            if start <= address - self.base < start + raw:
                return address - self.base - start + place
        raise SystemExit(f'{address:#x} is not in the file')

    def read(self, address, size):
        at = self.offset(address)
        return bytes(self.data[at:at + size])

    def patch(self, address, old, new):
        """Replace bytes; `old` must be what is there."""
        if len(old) != len(new) or self.read(address, len(old)) != old:
            raise SystemExit(f'{address:#x}: {self.read(address, len(old)).hex()} instead of {old.hex()}')
        at = self.offset(address)
        self.data[at:at + len(new)] = new

    def write(self, address, new):
        at = self.offset(address)
        self.data[at:at + len(new)] = new

    def next_address(self):
        size, start, _, _ = self.rows()[-1]
        return self.base + (start + size + 0xFFF & ~0xFFF)

    def append(self, name, address, content, flags, zeroed=False):
        if address != self.next_address():
            raise SystemExit(f'{name} does not follow the last section')
        head = self.table + 40 * self.count
        if head + 40 > struct.unpack_from('<I', self.data, self.pe + 84)[0]:
            raise SystemExit('no room for another section header')
        size = len(content)
        raw = b'' if zeroed else bytes(content) + bytes(-size % 0x1000)
        self.data += bytes(-len(self.data) % 0x1000)
        struct.pack_into('<8s6IHHI', self.data, head, name.encode(), size, address - self.base,
                         len(raw), len(self.data) if raw else 0, 0, 0, 0, 0, flags)
        self.data += raw
        self.count += 1
        struct.pack_into('<H', self.data, self.pe + 6, self.count)
        struct.pack_into('<I', self.data, self.pe + 80, self.next_address() - self.base)
