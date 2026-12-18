"""Whole endpoint allocator through the real endpoint-list receive link."""
import csv
import json
from pathlib import Path
import struct
import tomllib
from capstone.x86 import X86_OP_IMM,X86_OP_MEM,X86_INS_PUSH,X86_INS_MOV,X86_REG_ESP
import pefile
import linked_pe as core
import linked_bad_alloc_origins as bad
import linked_noreturn as nr
from linked_logic_error_origins import require,named,digest
from workflow_manifest import load_manifest

ROOT=Path(__file__).resolve().parents[1]
ANCHORS=ROOT/'config/linked-endpoint-allocator-origin-anchors.toml'
UNIT='exact-first-network-rejection'
SYMBOL='?allocate@?$allocator@UNetworkReceiveAddress16@th105@@@std@@QAEPAUNetworkReceiveAddress16@th105@@I@Z'
GROWTH_PREFIX='?_Insert_n@?$vector@UNetworkReceiveAddress16@th105@@'
CALLS={
 '??2@YAPAXI@Z':('libcmt:new.obj',0x689dcb),
 '??0exception@std@@QAE@ABQBD@Z':('libcmt:stdexcpt.obj',0x689f1c),
 '__CxxThrowException@8':('libcmt:throw.obj',0x68a153),
 '??1exception@std@@UAE@XZ':('libcmt:stdexcpt.obj',0x689fda),
 '??0exception@std@@QAE@ABV01@@Z':('libcmt:stdexcpt.obj',0x689f82),
}

def validate_spec(spec,selected,units,target_sha):
    require(set(spec)=={'schema_version','target_sha256','unit','anchors'}
            and type(spec['schema_version'])is int and spec['schema_version']==2
            and spec['target_sha256']==target_sha and spec['unit']==UNIT,'endpoint allocator schema/target/unit differs')
    require(len(spec['anchors'])==len(selected)==1,'endpoint allocator needs one whole root')
    a=spec['anchors'][0]
    require(set(a)=={'address','size','symbol','sha256'}and a['address']=='0x00413CC0'and type(a['size'])is int
            and a['size']==81 and a['symbol']==SYMBOL and selected[0]['address']==a['address']
            and int(selected[0]['size'],0)==81 and isinstance(a['sha256'],str)and len(a['sha256'])==64
            and all(c in '0123456789abcdef'for c in a['sha256']),
            'endpoint allocator typed selection differs')
    u=units[UNIT]
    require(u.get('kind')=='linked_candidate' and u.get('profile')==core.PROFILE
            and u.get('enable_gs')is True and u.get('link_runtime')=='static'
            and u.get('source')=='src/network/transport/NetworkWinsockReceiveLinked.cpp'
            and '0x00415C10' in {f['address'] for f in u['functions']},
            'endpoint allocator needs the checked endpoint-list receive link')
    return u,a

def canonical_allocator(raw,start,target,callmap,source_info,source_vtable):
    throw=next(a for a,(n,t)in callmap.items()if n==bad.THROW)
    instructions=bad.allocator_cfg(raw,start,throw,[14,54,77],body_size=81)
    by={i.address-start:i for i in instructions};push=by.get(58);store=by.get(68)
    require(push is not None and push.id==X86_INS_PUSH and push.size==5
            and push.operands[0].type==X86_OP_IMM and push.operands[0].imm==source_info,
            'endpoint allocator actual ThrowInfo argument differs')
    require(raw[63:68]==bytes.fromhex('8d4c240851')and store is not None
            and store.id==X86_INS_MOV and store.size==8
            and store.operands[0].type==X86_OP_MEM and store.operands[0].size==4
            and store.operands[0].mem.base==X86_REG_ESP and not store.operands[0].mem.index
            and store.operands[0].mem.disp==12 and store.operands[1].type==X86_OP_IMM
            and store.operands[1].imm==source_vtable,'endpoint allocator actual bad_alloc object argument differs')
    b=bytearray(raw);calls=[]
    for off in (14,54,77):
        dest=start+off+4+struct.unpack_from('<i',raw,off)[0]
        require(dest in callmap,'endpoint allocator unproved callee')
        n,to=callmap[dest];struct.pack_into('<i',b,off,to-target-off-4);calls.append(dict(offset=off,symbol=n,target=to))
    require([r['symbol']for r in calls]==['??2@YAPAXI@Z','??0exception@std@@QAE@ABQBD@Z',bad.THROW],
            'endpoint allocator call roles differ')
    struct.pack_into('<I',b,59,0x6e3c18);struct.pack_into('<I',b,72,0x6c05a0)
    bad.allocator_cfg(bytes(b),target,nr.THROW,[14,54,77],body_size=81)
    return bytes(b),calls

def qualify(pe,game,functions,symbols,owner,anchor,rows,read):
    callmap={named(symbols,n,file):(n,target) for n,(file,target) in CALLS.items()}
    throw=bad.throw_witness(pe,game,functions,symbols,read)
    sv=named(symbols,bad.VTABLE,owner.replace('.ltcg.obj','.coff1.obj'))
    require(core.primary_type_name(pe,sv)==core.primary_type_name(game,0x6c05a0)=='.?AVbad_alloc@std@@',
            'endpoint allocator actual bad_alloc RTTI differs')
    source_info,metadata=bad.throw_metadata(pe,game,symbols,read,source_owner=owner)
    vt=[dict(source_address=sv,target_address=0x6c05a0,symbol=bad.VTABLE,target_key='native-bad-alloc')]
    def resolve(at):
        require(at in callmap,'endpoint allocator support has an unproved call')
        return callmap[at]
    support=[]
    for n,target,size,tail in [(bad.DTOR,0x401630,11,True),(bad.COPY,0x402680,25,False)]:
        at=named(symbols,n,'i '+owner);raw=core.linked_body(pe,functions,at);require(len(raw)==size,'endpoint allocator support extent differs')
        b,calls,refs=core.canonicalize(raw,at,target,[],resolve,(core.IMAGE_BASE,core.IMAGE_BASE+pe.OPTIONAL_HEADER.SizeOfImage),
            (0x400000,0x706000),vtables=vt,tail=tail)
        require(b==read(target,size),'endpoint allocator complete support body differs')
        core.validate_body_relocations(pe,at,size,refs);support.append(dict(symbol=n,address=hex(target),size=size,sha256=digest(b)))
    start=named(symbols,SYMBOL,'i '+owner)
    require(functions.get(start)==[(SYMBOL,'i '+owner)],'endpoint allocator must have unique actual CIL ownership')
    require(all(core.IMAGE_BASE+e.address!=start for e in pe.DIRECTORY_ENTRY_EXPORT.symbols),
            'endpoint allocator may not be a forced export')
    raw=core.linked_body(pe,functions,start);require(len(raw)==81,'endpoint allocator complete extent differs')
    canonical,calls=canonical_allocator(raw,start,0x413cc0,callmap,source_info,sv)
    require(canonical==read(0x413cc0,81)and digest(canonical)==anchor['sha256'],'endpoint allocator whole canonical bytes differ')
    core.validate_body_relocations(pe,start,81,[dict(field_offset=59),dict(field_offset=72)])
    require(pe.get_data(start+81-core.IMAGE_BASE,15)==read(0x413CC0+81,15)==b'\xcc'*15,
            'endpoint allocator alignment differs')
    core.validate_body_relocations(pe,start+81,15,[])
    allowed={i for off in (14,54,59,72,77)for i in range(off,off+4)}
    require(all(a==b for i,(a,b)in enumerate(zip(raw,canonical))if i not in allowed),'endpoint allocator changed a nonrelocation byte')
    hits=[r['address']for r in rows if int(r['size'],0)==81
          and canonical_allocator(raw,start,int(r['address'],0),callmap,source_info,sv)[0]==read(int(r['address'],0),81)]
    require(hits==['0x00413CC0'],'endpoint allocator whole canonical body is not inventory-unique')
    growth_name, = (n for n in symbols if n.startswith(GROWTH_PREFIX))
    parent=named(symbols,growth_name,'i '+owner)
    def edge(site,code):
        op, disp=struct.unpack('<Bi',code)
        require(op==0xE8,'endpoint growth allocation site is not a direct call')
        return site+5+disp
    require(edge(parent+0xDA,pe.get_data(parent+0xDA-core.IMAGE_BASE,5))==start
            and edge(0x4166CA,read(0x4166CA,5))==0x413CC0,
            'checked endpoint growth does not call the typed allocator')
    return dict(address='0x00413CC0',size=81,alignment_bytes=15,symbol=SYMBOL,sha256=digest(canonical),source_va=hex(start),
                parent=dict(symbol=growth_name,source_call=hex(parent+0xDA),native_call='0x004166CA'),
                calls=calls,inventory_hits=hits,throw=throw,metadata=metadata,support=support,masked_bytes=0,unequal_bytes=0)

def validate(rule,selected,rows,read,target_sha):
    try:
        require(ROOT/str(rule['linked_endpoint_allocator_anchor_file'])==ANCHORS,'unreviewed endpoint allocator anchor path')
        spec=tomllib.loads(ANCHORS.read_text());unit,anchor=validate_spec(spec,selected,load_manifest()['units'],target_sha)
        from build import build_unit
        build=build_unit(UNIT,unit,False,target_sha)
        peers=core.compare_linked(UNIT,unit,set())
        require(peers and all(p['result']=='exact' for p in peers),'accepted endpoint receive peer differs')
        image=ROOT/unit['object']
        pe=pefile.PE(str(image));game=pefile.PE(str(core.comparator().TARGET))
        maps=image.with_suffix('.map').read_text();functions=core.parse_map(maps);symbols=core.parse_map_symbols(maps)
        proof=qualify(pe,game,functions,symbols,image.with_suffix('.ltcg.obj').name,anchor,rows,read)
        proof.update(unit=UNIT,build=build,peers=peers,
                     anchor_sha256=core.sha(ANCHORS),image_sha256=core.sha(image),map_sha256=core.sha(image.with_suffix('.map')))
        output=ROOT/'build/origin-anchors/linked-endpoint-allocator.json';output.parent.mkdir(parents=True,exist_ok=True)
        output.write_text(json.dumps(proof,indent=2)+'\n');return []
    except (OSError,ValueError,KeyError,TypeError,RuntimeError,struct.error,pefile.PEFormatError)as exc:
        return [str(rule['id'])+': '+str(exc)]

def main():
    c=core.comparator();sha=c.verify_target();rows=list(csv.DictReader((ROOT/'config/functions.csv').open()))
    errors=validate(dict(id='vc8-linked-endpoint-allocator-106a',linked_endpoint_allocator_anchor_file=str(ANCHORS.relative_to(ROOT))),
                    [r for r in rows if r['address']=='0x00413CC0'],rows,c.target_bytes,sha)
    print(json.dumps(dict(errors=errors)));return bool(errors)

if __name__=='__main__':raise SystemExit(main())
