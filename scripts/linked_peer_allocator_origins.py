"""Whole peer allocator in the actual all-CIL UDP initialization graph."""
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
import linked_byte_allocator_origins as byte
import network_initialize_link as network
from linked_logic_error_origins import require,named,digest
from workflow_manifest import load_manifest

ROOT=Path(__file__).resolve().parents[1]
ANCHORS=ROOT/'config/linked-peer-allocator-origin-anchors.toml'
UNIT='cross-v106a-network-winsock-runtime'
SYMBOL='?allocate@?$allocator@UNetworkInitializePeer20@th105@@@std@@QAEPAUNetworkInitializePeer20@th105@@I@Z'
PARENT=network.EXPORTS[0]
PEER_VECTOR='@?$vector@UNetworkInitializePeer20@th105@@'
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
            and spec['target_sha256']==target_sha and spec['unit']==UNIT,'peer allocator schema/target/unit differs')
    require(len(spec['anchors'])==len(selected)==1,'peer allocator needs one whole root')
    a=spec['anchors'][0]
    require(set(a)=={'address','size','symbol','sha256'}and a['address']=='0x00413C60'and type(a['size'])is int
            and a['size']==81 and a['symbol']==SYMBOL and selected[0]['address']==a['address']
            and int(selected[0]['size'],0)==81 and isinstance(a['sha256'],str)and len(a['sha256'])==64
            and all(c in '0123456789abcdef'for c in a['sha256']),
            'peer allocator typed selection differs')
    u=units[UNIT]
    require(u.get('kind')=='probe'and u.get('profile')=='vc8-sp1-probe-o2'
            and u.get('enable_gs')is True and u.get('source')==network.SOURCES['initialize'],
            'peer allocator needs the actual complete initialization source')
    expected={str(p.relative_to(ROOT))for p in network.source_inputs()}
    require(isinstance(spec['source_pins'],dict)and set(spec['source_pins'])==expected
            and all(isinstance(v,str)and len(v)==64 and all(c in '0123456789abcdef'for c in v)for v in spec['source_pins'].values()),
            'peer allocator actual source closure differs')
    return u,a

def verify_sources(spec,tools):
    for name,sha in spec['source_pins'].items():
        p=(ROOT/name).resolve();p.relative_to(ROOT)
        require(digest(p.read_bytes().replace(b'\r\n',b'\n'))==sha,'peer allocator original caller source changed')
    for name,sha in HEADERS.items():require(core.sha(tools/name)==sha,'peer allocator original VC8 header changed')

def canonical_allocator(raw,start,target,callmap,source_info,source_vtable):
    throw=next(a for a,(n,t)in callmap.items()if n==bad.THROW)
    instructions=bad.allocator_cfg(raw,start,throw,[14,54,77],body_size=81)
    by={i.address-start:i for i in instructions};push=by.get(58);store=by.get(68)
    require(push is not None and push.id==X86_INS_PUSH and push.size==5
            and push.operands[0].type==X86_OP_IMM and push.operands[0].imm==source_info,
            'peer allocator actual ThrowInfo argument differs')
    require(raw[63:68]==bytes.fromhex('8d4c240851')and store is not None
            and store.id==X86_INS_MOV and store.size==8
            and store.operands[0].type==X86_OP_MEM and store.operands[0].size==4
            and store.operands[0].mem.base==X86_REG_ESP and not store.operands[0].mem.index
            and store.operands[0].mem.disp==12 and store.operands[1].type==X86_OP_IMM
            and store.operands[1].imm==source_vtable,'peer allocator actual bad_alloc object argument differs')
    b=bytearray(raw);calls=[]
    for off in (14,54,77):
        dest=start+off+4+struct.unpack_from('<i',raw,off)[0]
        require(dest in callmap,'peer allocator unproved callee')
        n,to=callmap[dest];struct.pack_into('<i',b,off,to-target-off-4);calls.append(dict(offset=off,symbol=n,target=to))
    require([r['symbol']for r in calls]==['??2@YAPAXI@Z','??0exception@std@@QAE@ABQBD@Z',bad.THROW],
            'peer allocator call roles differ')
    struct.pack_into('<I',b,59,0x6e3c18);struct.pack_into('<I',b,72,0x6c05a0)
    bad.allocator_cfg(bytes(b),target,nr.THROW,[14,54,77],body_size=81)
    return bytes(b),calls

def qualify_assignment(pe,functions,symbols,owner,parent,read):
    def member(prefix):
        names=[n for n in symbols if n.startswith(prefix+PEER_VECTOR)]
        require(len(names)==1,'expected a unique native peer vector member: '+prefix)
        return names[0],named(symbols,names[0],'i '+owner)

    assign,assign_va=member('?_Assign_n')
    erase,erase_va=member('?erase')
    growth,growth_va=member('?_Insert_n')
    parent_ins=core.decode_closed_body(core.linked_body(pe,functions,parent),parent)
    require(sum(i.mnemonic=='call' and i.operands[0].type==X86_OP_IMM
                and i.operands[0].imm==assign_va for i in parent_ins)==1,
            'initializer does not call the selected peer assignment')
    invalid='__invalid_parameter_noinfo'
    invalid_va=byte.import_callable(pe,functions,symbols,invalid,'_invalid_parameter_noinfo')
    check='@__security_check_cookie@4'
    cookie=named(symbols,'___security_cookie','msvcrt:gs_cookie.obj')
    require(core.pe_data(pe,cookie,4)==read(0x6f7a88,4),'peer assignment cookie differs')
    calls={erase_va:(erase,0x413be0),growth_va:(growth,0x413ec0),
           invalid_va:(invalid,0x68a143),named(symbols,check,'msvcrt:secchk.obj'):(check,0x689d25)}
    refs=[dict(kind='runtime',symbol='___security_cookie',source_address=cookie,address=0x6f7a88,size=4)]
    results=[]
    for name,va,at,size,pads,absolute,offsets in (
        (assign,assign_va,0x4139d0,120,8,refs,[0x2b,0x38,0x47,0x54,0x60,0x6e]),
        (erase,erase_va,0x413be0,114,14,[],[0x11]),
    ):
        raw=core.linked_body(pe,functions,va)
        require(len(raw)==size,'peer assignment/erase callable extent differs')
        canonical,edges,fields=core.canonicalize(raw,va,at,[],calls.__getitem__,
            (core.IMAGE_BASE,core.IMAGE_BASE+pe.OPTIONAL_HEADER.SizeOfImage),
            (0x400000,0x706000),internal_refs=absolute)
        require(canonical==read(at,size) and [x['offset'] for x in edges]==offsets,
                f'peer assignment/erase differs at {at:#x}')
        pad=pe.get_data(va+size-core.IMAGE_BASE,pads)
        require(pad==read(at+size,pads)==b'\xcc'*pads,'peer assignment/erase alignment differs')
        core.validate_body_relocations(pe,va,size+pads,fields)
        results.append(dict(symbol=name,address=hex(at),size=size,sha256=digest(canonical),
                            alignment_bytes=pads,calls=edges,absolute=fields))
    return results


def qualify_growth(pe,functions,symbols,owner,read):
    address=0x413ec0
    peer='NetworkInitializePeer20@th105@@'
    def member(prefix,member_owner):
        names=[n for n in symbols if n.startswith(prefix)]
        require(len(names)==1,'expected one growth member: '+prefix)
        return names[0],named(symbols,names[0],member_owner)

    name,start=member('?_Insert_n'+PEER_VECTOR,'i '+owner)
    handler_name='__ehhandler$'+name
    handler=named(symbols,handler_name,'CIL library: CIL module')
    src=lambda a,n:pe.get_data(a-core.IMAGE_BASE,n)
    word=lambda a:struct.unpack('<I',src(a,4))[0]
    native_word=lambda a:struct.unpack('<I',read(a,4))[0]
    info=word(handler+28)
    unwind,tries=word(info+8),word(info+16)
    binding=lambda symbol,a,t,n,kind:dict(symbol=symbol,source_address=a,address=t,size=n,kind=kind)
    roles={}
    for symbol,export,to in [('??3@YAXPAX@Z','??3@YAXPAX@Z',0x6898ea),
                             (bad.THROW,'_CxxThrowException',0x68a153),
                             ('___CxxFrameHandler3','__CxxFrameHandler3',0x6899e7)]:
        roles[byte.import_callable(pe,functions,symbols,symbol,export)]=(symbol,to)
    check='@__security_check_cookie@4'
    roles[named(symbols,check,'msvcrt:secchk.obj')]=(check,0x689d25)
    cookie=named(symbols,'___security_cookie','msvcrt:gs_cookie.obj')
    require(core.pe_data(pe,cookie,4)==read(0x6f7a88,4),'peer growth cookie differs')
    leaves=[]
    for prefix,t,n,pad,member_owner in (
        ('?_Xlen'+PEER_VECTOR,0x40aaf0,0,(), 'i '+owner),
        (SYMBOL,0x413c60,0,(), 'i '+owner),
        ('??$_Umove@PAU'+peer,0x414490,34,(),owner),
        ('??$fill@PAU'+peer,0x4144c0,38,(0x4144cd,), 'i '+owner),
        ('??$_Unchecked_move_backward@PAU'+peer,0x4144f0,58,(), 'i '+owner),
        ('??$_Uninit_fill_n@PAU'+peer,0x414590,45,(0x41459d,), 'i '+owner),
        ('??$_Uninit_copy@PAU'+peer,0x4145c0,45,(0x4145cd,), 'i '+owner),
        ('??$_Uninit_copy@PBU'+peer,0x4145c0,45,(0x4145cd,), 'i '+owner),
    ):
        sym,a=member(prefix,member_owner)
        roles[a]=(sym,t)
        if n:leaves.append((a,t,n,pad))

    def compare(a,t,n,pad=(),refs=(),entries=(),tail=False):
        raw=src(a,n)
        data,rel,absolute=core.canonicalize(raw,a,t,[],roles.__getitem__,
            (core.IMAGE_BASE,core.IMAGE_BASE+pe.OPTIONAL_HEADER.SizeOfImage),(0x400000,0x706000),
            internal_refs=list(refs),alignment_sites={a+q-t for q in pad},extra_entries=tuple(entries),tail=tail)
        require(data==read(t,n),f'peer growth bytes differ at {t:#x}')
        core.validate_body_relocations(pe,a,n,absolute)
        return dict(address=hex(t),size=n,sha256=digest(data),calls=rel,absolute=absolute)

    def metadata(a,t,n,fields=()):
        raw=bytearray(src(a,n))
        for offset,value in fields:
            struct.pack_into('<I',raw,offset,value)
        core.validate_body_relocations(pe,a,n,[dict(field_offset=i) for i,_ in fields])
        require(raw==read(t,n),f'peer growth EH table differs at {t:#x}')
        return dict(address=hex(t),size=n,sha256=digest(raw))

    target_info=0x6e4918
    eh=[compare(handler,0x6be180,37,refs=[binding('FuncInfo',info,target_info,36,'eh_info')],tail=True),
        metadata(info,target_info,36,[(8,0x6e48b0),(16,0x6e48f0)]),metadata(unwind,0x6e48b0,32)]
    entries=[]
    for i,entry in enumerate((0x414039,0x414045)):
        row,native_row=tries+20*i,0x6e48f0+20*i
        catch,native_catch=word(row+16),native_word(native_row+16)
        ca=word(catch+12)
        require(ca-start==entry-address and native_word(native_catch+12)==entry
                and any(s.startswith('__catch$'+name+'$') for s,_ in functions.get(ca,[])),
                'peer growth catch ownership differs')
        entries.append(ca)
        eh.extend([metadata(row,native_row,20,[(16,native_catch)]),metadata(catch,native_catch,16,[(12,entry)])])
    body=compare(start,address,590,refs=[binding(handler_name,handler,0x6be180,37,'eh_handler'),
        binding('___security_cookie',cookie,0x6f7a88,4,'runtime')],entries=entries)
    require(len(body['calls'])==15 and min(a for a in functions if a>start and a not in entries)==start+592,
            'unexpected call inventory or end of peer growth')
    trailing=src(start+590,2)
    require(trailing==read(address+590,2)==b'\xcc\xcc','peer growth alignment differs')
    core.validate_body_relocations(pe,start+590,2,[])
    padding=dict(address=hex(address+590),size=2,sha256=digest(trailing))
    support=[]
    for a,t,n,pad in leaves:
        require(core.linked_body(pe,functions,a)==src(a,n),f'peer growth support extent differs at {t:#x}')
        leaf=compare(a,t,n,pad)
        pad_size=-(t+n)%16
        if pad_size:
            require(src(a+n,pad_size)==read(t+n,pad_size)==b'\xcc'*pad_size,
                    f'peer growth support alignment differs at {t:#x}')
            core.validate_body_relocations(pe,a+n,pad_size,[])
        leaf['alignment_bytes']=pad_size
        support.append(leaf)
    return dict(body=body,alignment=padding,eh=eh,support=support)


def qualify(pe,game,functions,symbols,owner,anchor,rows,read):
    callmap={byte.import_callable(pe,functions,symbols,n,exp):(n,target)for n,(exp,target)in IMPORTS.items()}
    throw=byte.native_throw(game,read)
    sv=named(symbols,bad.VTABLE,'main.obj')
    require(core.primary_type_name(pe,sv)==core.primary_type_name(game,0x6c05a0)=='.?AVbad_alloc@std@@',
            'peer allocator actual bad_alloc RTTI differs')
    source_info,metadata=bad.throw_metadata(pe,game,symbols,read,source_owner='peer.obj',
        exception_copy_owner='msvcrt:MSVCR80.dll',type_info_owner='msvcrt:ti_inst.obj')
    vt=[dict(source_address=sv,target_address=0x6c05a0,symbol=bad.VTABLE,target_key='native-bad-alloc')]
    def resolve(at):
        require(at in callmap,'peer allocator support has an unproved call')
        return callmap[at]
    support=[]
    for n,target,size,tail in [(bad.DTOR,0x401630,11,True),(bad.COPY,0x402680,25,False)]:
        at=named(symbols,n,'i peer.obj');raw=core.linked_body(pe,functions,at);require(len(raw)==size,'peer allocator support extent differs')
        b,calls,refs=core.canonicalize(raw,at,target,[],resolve,(core.IMAGE_BASE,core.IMAGE_BASE+pe.OPTIONAL_HEADER.SizeOfImage),
            (0x400000,0x706000),vtables=vt,tail=tail)
        require(b==read(target,size),'peer allocator complete support body differs')
        core.validate_body_relocations(pe,at,size,refs);support.append(dict(symbol=n,address=hex(target),size=size,sha256=digest(b)))
    start=named(symbols,SYMBOL,'i '+owner)
    require(functions.get(start)==[(SYMBOL,'i '+owner)],'peer allocator must have unique actual CIL ownership')
    require(all(core.IMAGE_BASE+e.address!=start for e in pe.DIRECTORY_ENTRY_EXPORT.symbols),
            'peer allocator may not be a forced export')
    raw=core.linked_body(pe,functions,start);require(len(raw)==81,'peer allocator complete extent differs')
    canonical,calls=canonical_allocator(raw,start,0x413c60,callmap,source_info,sv)
    require(canonical==read(0x413c60,81)and digest(canonical)==anchor['sha256'],'peer allocator whole canonical bytes differ')
    core.validate_body_relocations(pe,start,81,[dict(field_offset=59),dict(field_offset=72)])
    allowed={i for off in (14,54,59,72,77)for i in range(off,off+4)}
    require(all(a==b for i,(a,b)in enumerate(zip(raw,canonical))if i not in allowed),'peer allocator changed a nonrelocation byte')
    hits=[r['address']for r in rows if int(r['size'],0)==81
          and canonical_allocator(raw,start,int(r['address'],0),callmap,source_info,sv)[0]==read(int(r['address'],0),81)]
    require(hits==['0x00413C60'],'peer allocator whole canonical body is not inventory-unique')
    exports={core.IMAGE_BASE+e.address for e in pe.DIRECTORY_ENTRY_EXPORT.symbols}
    require(exports=={named(symbols,n,owner)for n in network.EXPORTS},'network public exports changed')
    parent=named(symbols,PARENT,owner);parent_raw=core.linked_body(pe,functions,parent)
    native_parent=read(0x412e10,441)
    require(digest(native_parent)=='e1f2b573d83afe2ba21e29b92e87702aad50aad9427e80f24ea90b02d394a686',
            'peer whole native initialization identity changed')
    core.decode_closed_body(parent_raw,parent);core.decode_closed_body(native_parent,0x412e10)
    entry=named(symbols,'_network_winsock_receive_thread@4','main.obj')
    loop=named(symbols,'?receive_loop@NetworkWinsockReceiveView@th105@@QAEXXZ','main.obj')
    entry_raw=core.linked_body(pe,functions,entry)
    require(len(entry_raw)==14,'network actual receive entry extent differs')
    def entry_call(at):
        require(at==loop,'network actual receive entry callee differs')
        return '?receive_loop@NetworkWinsockReceiveView@th105@@QAEXXZ',0x41d7c0
    entry_bytes,entry_calls,entry_refs=core.canonicalize(entry_raw,entry,0x41d7b0,[],entry_call,
        (core.IMAGE_BASE,core.IMAGE_BASE+pe.OPTIONAL_HEADER.SizeOfImage),(0x400000,0x706000))
    require(entry_bytes==read(0x41d7b0,14),'network existing receive entry is not whole canonical')
    core.validate_body_relocations(pe,entry,14,entry_refs)
    assignment=qualify_assignment(pe,functions,symbols,owner,parent,read)
    growth=qualify_growth(pe,functions,symbols,owner,read)
    return dict(address='0x00413C60',size=81,symbol=SYMBOL,sha256=digest(canonical),source_va=hex(start),
                assignment=assignment,growth=growth,
                unaccepted_parent=dict(symbol=PARENT,source_size=len(parent_raw),native_size=441),
                existing_entry=dict(address='0x0041D7B0',size=14,sha256=digest(entry_bytes)),
                calls=calls,inventory_hits=hits,throw=throw,metadata=metadata,support=support,masked_bytes=0,unequal_bytes=0)

def validate(rule,selected,rows,read,target_sha):
    try:
        require(ROOT/str(rule['linked_peer_allocator_anchor_file'])==ANCHORS,'unreviewed peer allocator anchor path')
        spec=tomllib.loads(ANCHORS.read_text());unit,anchor=validate_spec(spec,selected,load_manifest()['units'],target_sha)
        tools,pins=core.pinned_tools(False);verify_sources(spec,tools)
        image,build=network.build()
        pe=pefile.PE(str(image));game=pefile.PE(str(core.comparator().TARGET))
        maps=image.with_suffix('.map').read_text();functions=core.parse_map(maps);symbols=core.parse_map_symbols(maps)
        proof=qualify(pe,game,functions,symbols,'initialize.obj',anchor,rows,read)
        proof.update(unit=UNIT,build=build,source_pins=spec['source_pins'],headers=HEADERS,tool_pins=pins,
                     validator_sha256=core.sha(Path(__file__)),metadata_validator_sha256=core.sha(Path(bad.__file__)),
                     import_validator_sha256=core.sha(Path(byte.__file__)),
                     anchor_sha256=core.sha(ANCHORS),image_sha256=core.sha(image),map_sha256=core.sha(image.with_suffix('.map')),
                     scope='native peer allocation, assignment, erase and growth; initializer not matched')
        output=ROOT/'build/origin-anchors/linked-peer-allocator.json';output.parent.mkdir(parents=True,exist_ok=True)
        output.write_text(json.dumps(proof,indent=2)+'\n');return []
    except (OSError,ValueError,KeyError,TypeError,RuntimeError,struct.error,pefile.PEFormatError)as exc:
        return [str(rule['id'])+': '+str(exc)]

def main():
    c=core.comparator();sha=c.verify_target();rows=list(csv.DictReader((ROOT/'config/functions.csv').open()))
    errors=validate(dict(id='vc8-linked-peer-allocator-106a',linked_peer_allocator_anchor_file=str(ANCHORS.relative_to(ROOT))),
                    [r for r in rows if r['address']=='0x00413C60'],rows,c.target_bytes,sha)
    print(json.dumps(dict(errors=errors)));return bool(errors)

if __name__=='__main__':raise SystemExit(main())
