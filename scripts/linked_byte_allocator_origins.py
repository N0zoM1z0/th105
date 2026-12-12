"""Replay byte-vector insertion and allocation from the exact tracked-key context."""
import csv
import json
from pathlib import Path
import struct
import tomllib
import capstone
from capstone.x86 import X86_OP_IMM,X86_OP_MEM,X86_INS_PUSH,X86_INS_MOV,X86_REG_ESP
import pefile
import linked_pe as core
import linked_bad_alloc_origins as bad
import linked_noreturn as nr
from linked_logic_error_origins import require,named,digest
from workflow_manifest import load_manifest,source_dependencies

ROOT=Path(__file__).resolve().parents[1]
ANCHORS=ROOT/'config/linked-byte-allocator-origin-anchors.toml'
UNIT='exact-first-input-state-update'
SYMBOL='?allocate@?$allocator@E@std@@QAEPAEI@Z'
INSERT_SOURCE='src/library/TrackedKeyVectorInsert.cpp'
LENGTH_SOURCE='src/library/TrackedKeyVectorLength.cpp'
ROOTS={'0x0040A550','0x0040A6C0'}
HEADERS={
 'include/xmemory':'83a2121ebc455b25493a689a4fb299db0ca848ffc29668159bc9fb5faa95e50b',
 'include/new':'f780d7ea19c2a9666ae5ad3ad7cc9e42d2fc91b0a182d48dbc4d40489c5f4a61',
 'include/exception':'9a96028515808d3390dfe3ef14eb16fb881dd8ff133090d7bce6892466193ac6',
 'include/xstddef':'965b7cd738ab5786c5247be13c1f5399bf13ef9864e05598bb03476483bc5e91',
}
IMPORTS={
 '??2@YAPAXI@Z':('??2@YAPAXI@Z',0x689dcb),
 '??0exception@std@@QAE@ABQBD@Z':('??0exception@std@@QAE@ABQBD@Z',0x689f1c),
 '__CxxThrowException@8':('_CxxThrowException',0x68a153),
 '??1exception@std@@UAE@XZ':('??1exception@std@@UAE@XZ',0x689fda),
 '??0exception@std@@QAE@ABV01@@Z':('??0exception@std@@QAE@ABV01@@Z',0x689f82),
}

def validate_spec(spec,selected,units,target_sha):
    require(set(spec)=={'schema_version','target_sha256','unit','source_pins','anchors'}
            and type(spec['schema_version'])is int and spec['schema_version']==1
            and spec['target_sha256']==target_sha and spec['unit']==UNIT,'byte allocator schema/target/unit differs')
    require(len(spec['anchors'])==len(selected)==1,'byte allocator needs one whole root')
    a=spec['anchors'][0]
    require(set(a)=={'address','size','symbol','sha256'}and a['address']=='0x0040AB70'and type(a['size'])is int
            and a['size']==78 and a['symbol']==SYMBOL and selected[0]['address']==a['address']
            and int(selected[0]['size'],0)==78 and isinstance(a['sha256'],str)and len(a['sha256'])==64
            and all(c in '0123456789abcdef'for c in a['sha256']),
            'byte allocator typed selection differs')
    u=units[UNIT]
    require(u.get('kind')=='linked_candidate'and u.get('profile')==core.PROFILE
            and u.get('link_runtime')=='import'and u.get('enable_gs')is False
            and u.get('source')=='src/input/InputStateTableUpdateLinked.cpp'
            and u.get('linked_cil_sources')==[dict(source=INSERT_SOURCE,inline_mode='default')]
            and len(u['functions'])==2 and {f['address'] for f in u['functions']}==ROOTS
            and u.get('linked_coff_sources')==[LENGTH_SOURCE], 'byte allocator needs its actual input owner context')
    expected={str(p.relative_to(ROOT))for p in source_dependencies(u)}
    require(isinstance(spec['source_pins'],dict)and set(spec['source_pins'])==expected
            and all(isinstance(v,str)and len(v)==64 and all(c in '0123456789abcdef'for c in v)for v in spec['source_pins'].values()),
            'byte allocator actual source closure differs')
    return u,a

def verify_sources(spec,tools):
    for name,sha in spec['source_pins'].items():
        p=(ROOT/name).resolve();p.relative_to(ROOT)
        require(digest(p.read_bytes().replace(b'\r\n',b'\n'))==sha,'byte allocator original caller source changed')
    for name,sha in HEADERS.items():require(core.sha(tools/name)==sha,'byte allocator original VC8 header changed')

def import_callable(pe,functions,symbols,symbol,export_name):
    at=named(symbols,symbol,'msvcrt:MSVCR80.dll')
    require(functions.get(at)==[(symbol,'msvcrt:MSVCR80.dll')],'byte allocator import source aliases differ')
    body=pe.get_data(at-core.IMAGE_BASE,6)
    require(len(body)==6 and body[:2]==b'\xff\x25','byte allocator runtime entry is not a complete import thunk')
    slot=struct.unpack_from('<I',body,2)[0]
    require(bad.import_at(pe,slot)==[('msvcr80.dll',export_name)],'byte allocator named runtime import differs')
    return at

def native_throw(game,read):
    require(digest(read(nr.THROW,nr.THROW_SIZE))==nr.THROW_SHA
            and digest(read(nr.RECORD,32))==nr.RECORD_SHA
            and struct.unpack_from('<I',read(nr.RECORD,32),4)[0]==1
            and bad.import_at(game,0x6c015c)==[('kernel32.dll','RaiseException')],
            'byte allocator complete noncontinuable throw witness differs')
    return dict(size=74,sha256=nr.THROW_SHA,record_size=32,record_sha256=nr.RECORD_SHA,noncontinuable=True)

def canonical_allocator(raw,start,target,callmap,source_info,source_vtable):
    throw=next(a for a,(n,t)in callmap.items()if n==bad.THROW)
    instructions=bad.allocator_cfg(raw,start,throw,[11,51,74],body_size=78)
    by={i.address-start:i for i in instructions};push=by.get(55);store=by.get(65)
    require(push is not None and push.id==X86_INS_PUSH and push.size==5
            and push.operands[0].type==X86_OP_IMM and push.operands[0].imm==source_info,
            'byte allocator actual ThrowInfo argument differs')
    require(raw[60:65]==bytes.fromhex('8d4c240851')and store is not None
            and store.id==X86_INS_MOV and store.size==8
            and store.operands[0].type==X86_OP_MEM and store.operands[0].size==4
            and store.operands[0].mem.base==X86_REG_ESP and not store.operands[0].mem.index
            and store.operands[0].mem.disp==12 and store.operands[1].type==X86_OP_IMM
            and store.operands[1].imm==source_vtable,'byte allocator actual bad_alloc object argument differs')
    b=bytearray(raw);calls=[]
    for off in (11,51,74):
        dest=start+off+4+struct.unpack_from('<i',raw,off)[0]
        require(dest in callmap,'byte allocator unproved callee')
        n,to=callmap[dest];struct.pack_into('<i',b,off,to-target-off-4);calls.append(dict(offset=off,symbol=n,target=to))
    require([r['symbol']for r in calls]==['??2@YAPAXI@Z','??0exception@std@@QAE@ABQBD@Z',bad.THROW],
            'byte allocator call roles differ')
    struct.pack_into('<I',b,56,0x6e3c18);struct.pack_into('<I',b,69,0x6c05a0)
    bad.allocator_cfg(bytes(b),target,nr.THROW,[11,51,74],body_size=78)
    return bytes(b),calls

def qualify(pe,game,functions,symbols,owner,allocator_owner,anchor,rows,read):
    callmap={import_callable(pe,functions,symbols,n,exp):(n,target)for n,(exp,target)in IMPORTS.items()}
    throw=native_throw(game,read)
    # The COFF length-failure input also instantiates the SDK bad_alloc vtable.
    sv=named(symbols,bad.VTABLE,owner.replace('.ltcg.obj','.coff0.obj'))
    require(core.primary_type_name(pe,sv)==core.primary_type_name(game,0x6c05a0)=='.?AVbad_alloc@std@@',
            'byte allocator actual bad_alloc RTTI differs')
    source_info,metadata=bad.throw_metadata(pe,game,symbols,read,source_owner=owner,
        exception_copy_owner='msvcrt:MSVCR80.dll',type_info_owner='msvcrt:ti_inst.obj')
    vt=[dict(source_address=sv,target_address=0x6c05a0,symbol=bad.VTABLE,target_key='native-bad-alloc')]
    def resolve(at):
        require(at in callmap,'byte allocator support has an unproved call')
        return callmap[at]
    support=[]
    for n,target,size,tail in [(bad.DTOR,0x401630,11,True),(bad.COPY,0x402680,25,False)]:
        at=named(symbols,n,'i '+owner);raw=core.linked_body(pe,functions,at);require(len(raw)==size,'byte allocator support extent differs')
        b,calls,refs=core.canonicalize(raw,at,target,[],resolve,(core.IMAGE_BASE,core.IMAGE_BASE+pe.OPTIONAL_HEADER.SizeOfImage),
            (0x400000,0x706000),vtables=vt,tail=tail)
        require(b==read(target,size),'byte allocator complete support body differs')
        core.validate_body_relocations(pe,at,size,refs);support.append(dict(symbol=n,address=hex(target),size=size,sha256=digest(b)))
    start=named(symbols,SYMBOL,'i '+allocator_owner)
    require(functions.get(start)==[(SYMBOL,'i '+allocator_owner)],'byte allocator must have unique actual CIL ownership')
    require(all(core.IMAGE_BASE+e.address!=start for e in pe.DIRECTORY_ENTRY_EXPORT.symbols),
            'byte allocator may not be a forced export')
    raw=core.linked_body(pe,functions,start);require(len(raw)==78,'byte allocator complete extent differs')
    canonical,calls=canonical_allocator(raw,start,0x40ab70,callmap,source_info,sv)
    require(canonical==read(0x40ab70,78)and digest(canonical)==anchor['sha256'],'byte allocator whole canonical bytes differ')
    core.validate_body_relocations(pe,start,78,[dict(field_offset=56),dict(field_offset=69)])
    allowed={i for off in (11,51,56,69,74)for i in range(off,off+4)}
    require(all(a==b for i,(a,b)in enumerate(zip(raw,canonical))if i not in allowed),'byte allocator changed a nonrelocation byte')
    hits=[r['address']for r in rows if int(r['size'],0)==78
          and canonical_allocator(raw,start,int(r['address'],0),callmap,source_info,sv)[0]==read(int(r['address'],0),78)]
    require(hits==['0x0040AB70'],'byte allocator whole canonical body is not inventory-unique')
    return dict(address='0x0040AB70',size=78,symbol=SYMBOL,sha256=digest(canonical),source_va=hex(start),
                source_owner=allocator_owner,calls=calls,inventory_hits=hits,throw=throw,metadata=metadata,
                support=support,masked_bytes=0,unequal_bytes=0)

def qualify_growth(pe, functions, symbols, image, read):
    owner = 'i ' + image.with_suffix('.cil0.obj').name
    calls = {}

    def private(prefix, target, file=owner):
        name, = (s for s in symbols if s.startswith(prefix))
        a = named(symbols, name, file)
        require(functions[a] == [(name, file)] and
                all(core.IMAGE_BASE + e.address != a for e in pe.DIRECTORY_ENTRY_EXPORT.symbols),
                'byte-vector entry must be private: ' + name)
        calls[a] = name, target
        return a

    insert = private('?insert@?$vector@EV', 0x40A7F0)
    fill = private('?_Ufill@?$vector@EV', 0x40A870)
    growth = private('?_Insert_n@?$vector@EV', 0x40A920)
    private(SYMBOL, 0x40AB70)
    private('?_Xlen@?$vector@EV', 0x40AAF0, 'i ' + image.with_suffix('.coff0.obj').name)
    for sym, name, target in [('_memmove_s', 'memmove_s', 0x689EB0), ('_memset', 'memset', 0x68A440),
                              ('__invalid_parameter_noinfo', '_invalid_parameter_noinfo', 0x68A143),
                              ('??3@YAXPAX@Z', '??3@YAXPAX@Z', 0x6898EA)]:
        calls[import_callable(pe, functions, symbols, sym, name)] = sym, target

    def source(a, n):
        raw = pe.get_data(a - core.IMAGE_BASE, n)
        require(len(raw) == n, 'byte-vector code exceeds the linked image')
        return raw

    def edge(reader, at, target):
        op, disp = struct.unpack('<Bi', reader(at, 5))
        return op == 0xE8 and at + 5 + disp == target

    register = named(symbols, '?add_tracked_key@InputStateTableStorage@th105@@QAEXE@Z',
                     image.with_suffix('.ltcg.obj').name)
    for at, to, sa, target in [(register + 0xBC, insert, 0x40A77C, 0x40A7F0),
                              (insert + 0x46, growth, 0x40A836, 0x40A920),
                              (growth + 0xC7, fill, 0x40A9E7, 0x40A870),
                              (growth + 0x14E, fill, 0x40AA6E, 0x40A870)]:
        require(edge(source, at, to) and edge(read, sa, target), 'byte-vector caller edge differs')

    def replay(a, t, size, count):
        raw = core.linked_body(pe, functions, a)
        require(len(raw) == size, f'byte-vector extent differs at {t:#x}')
        canon, rels, fields = core.canonicalize(raw, a, t, [], calls.__getitem__,
            (core.IMAGE_BASE, core.IMAGE_BASE + pe.OPTIONAL_HEADER.SizeOfImage), (0x400000, 0x706000), [])
        native = read(t, size)
        if canon != native:
            raise ValueError(f'{t:#x}: {core.comparator().first_mismatch(native, canon, t)}')
        pad = -(t + size) % 16
        require(source(a + size, pad) == read(t + size, pad) == b'\xcc' * pad,
                f'byte-vector alignment differs at {t+size:#x}')
        core.validate_body_relocations(pe, a, size + pad, fields)
        require(len(rels) == count and not fields, f'byte-vector call inventory differs at {t:#x}')
        return dict(address=hex(t), source_address=hex(a), size=size, alignment_bytes=pad,
                    sha256=digest(canon), rel32=rels)

    return dict(insert=replay(insert, 0x40A7F0, 126, 5), fill=replay(fill, 0x40A870, 37, 0),
                insert_n=replay(growth, 0x40A920, 462, 12))


def validate(rule,selected,rows,read,target_sha):
    try:
        require(ROOT/str(rule['linked_byte_allocator_anchor_file'])==ANCHORS,'unreviewed byte allocator anchor path')
        spec=tomllib.loads(ANCHORS.read_text());unit,anchor=validate_spec(spec,selected,load_manifest()['units'],target_sha)
        tools,pins=core.pinned_tools(False);verify_sources(spec,tools)
        core.build_linked(UNIT,unit);roots=core.compare_linked(UNIT,unit,ROOTS)
        require(len(roots)==len(ROOTS) and {r.get('address') for r in roots}==ROOTS
                and all(r['result']=='exact' and r['target_sha256']==r['object_compared_sha256'] for r in roots),
                'byte allocator exact input roots failed fresh replay')
        image=ROOT/unit['object'];pe=pefile.PE(str(image));game=pefile.PE(str(core.comparator().TARGET))
        maps=image.with_suffix('.map').read_text();functions=core.parse_map(maps);symbols=core.parse_map_symbols(maps)
        proof=qualify(pe,game,functions,symbols,image.with_suffix('.ltcg.obj').name,
                      image.with_suffix('.cil0.obj').name,anchor,rows,read)
        growth = qualify_growth(pe, functions, symbols, image, read)
        proof.update(unit=UNIT,roots=roots,growth=growth,source_pins=spec['source_pins'],headers=HEADERS,tool_pins=pins,
                     validator_sha256=core.sha(Path(__file__)),metadata_validator_sha256=core.sha(Path(bad.__file__)),
                     anchor_sha256=core.sha(ANCHORS),image_sha256=core.sha(image),map_sha256=core.sha(image.with_suffix('.map')),
                     link_receipt_sha256=core.sha(image.with_suffix('.link.json')),
                     scope='checked byte-vector insertion, fill and allocator, including allocation throw metadata')
        output=ROOT/'build/origin-anchors/linked-byte-allocator.json';output.parent.mkdir(parents=True,exist_ok=True)
        output.write_text(json.dumps(proof,indent=2)+'\n');return []
    except (OSError,ValueError,KeyError,TypeError,RuntimeError,struct.error,pefile.PEFormatError)as exc:
        return [str(rule['id'])+': '+str(exc)]

def main():
    c=core.comparator();sha=c.verify_target();rows=list(csv.DictReader((ROOT/'config/functions.csv').open()))
    errors=validate(dict(id='vc8-linked-input-byte-allocator-106a',linked_byte_allocator_anchor_file=str(ANCHORS.relative_to(ROOT))),
                    [r for r in rows if r['address']=='0x0040AB70'],rows,c.target_bytes,sha)
    print(json.dumps(dict(errors=errors)));return bool(errors)

if __name__=='__main__':raise SystemExit(main())
