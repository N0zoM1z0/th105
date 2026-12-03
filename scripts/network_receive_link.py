"""Origin-only all-CIL link of the existing receive/peer/accept/thread sources.

Build the actual connected sources without extra helper exports.
"""
import json
import os
from pathlib import Path
import subprocess
import linked_pe as core
from workflow_manifest import source_dependencies
from linked_logic_error_origins import require,digest

ROOT=Path(__file__).resolve().parents[1]
OUTPUT=ROOT/'build/origin-anchors/network-receive-link'
SOURCES={
 'peer':'src/network/NetworkWinsockPeerRemoval.cpp',
 'accept':'src/network/NetworkWinsockAccept.cpp',
 'thread':'src/platform/BattleThreadHandleRuntime.cpp',
 'main':'src/network/NetworkWinsockReceiveThread.cpp',
}
EXPORTS=['_network_winsock_receive_thread@4',
 '?receive_loop@NetworkWinsockReceiveView@th105@@QAEXXZ',
 '?start_connection@NetworkWinsockReceiveView@th105@@QAEDPBDGPBXG@Z']
SDK='PlatformSDK/Lib/WS2_32.Lib'
SDK_SHA='fc1fbe94773a2bafd735b7123d31e5f9377d8381d704494a7757c8a2eccfec90'

def source_inputs():
    out=set()
    for name in SOURCES.values():out.update(source_dependencies(dict(source=name)))
    return sorted(out)

def build():
    c=core.comparator();target=c.verify_target();tools,pins=core.pinned_tools(False)
    paths=source_inputs()
    OUTPUT.mkdir(parents=True,exist_ok=True)
    sdk=tools/SDK;require(core.sha(sdk)==SDK_SHA,'network original Winsock import library changed')
    libraries=[tools/'lib/msvcrt.lib',tools/'lib/msvcprt.lib',sdk]
    keys=['__imp__EnterCriticalSection@4','__imp__LeaveCriticalSection@4',
          '__imp__TerminateProcess@8','__imp__GetCurrentProcess@0','__imp__UnhandledExceptionFilter@4',
          '__imp__SetUnhandledExceptionFilter@4','__imp__IsDebuggerPresent@0','__imp__GetExitCodeThread@8',
          '__imp__WaitForSingleObject@8','__imp__CloseHandle@4','__imp__SetThreadPriority@8',
          '__imp__CreateThread@24','__imp__timeGetTime@0']
    bindings=core.target_bindings(dict(link_data_targets=[n+'='+n for n in keys]))
    data=OUTPUT/'bindings.obj';data.write_bytes(core.absolute_data_object(bindings))
    env=os.environ.copy();env.update(WINEPREFIX=env.get('TH105_WINEPREFIX',str(ROOT/'.tools/wine-msvc8')),WINEARCH='win32',WINEDEBUG='-all')
    for key in ('CL','_CL_','LINK','_LINK_','INCLUDE','LIB','LIBPATH'):env[key]=''
    def win(p):return 'Z:'+str(p).replace('/','\\')
    commands=[];objects=[]
    def run(label,command):
        log=OUTPUT/(label+'.log');commands.append(command)
        with log.open('w')as stream:r=subprocess.run(command,cwd=ROOT,env=env,stdout=stream,stderr=subprocess.STDOUT)
        core.check_build_phase(label,r.returncode,log)
    for tag,source in SOURCES.items():
        obj=OUTPUT/(tag+'.obj');objects.append(obj);path=ROOT/source
        cmd=['wine',str(tools/'bin/cl.exe'),'/nologo','/c','/O2','/GL','/GS','/GR','/EHsc','/MT']
        cmd+=['/I'+win(p)for p in [ROOT/'src',tools/'include',tools/'PlatformSDK/Include']]
        cmd+=['/Fo'+win(obj),win(path)];run(tag+'-compile',cmd)
    image=OUTPUT/'Receive.dll';maps=image.with_suffix('.map')
    cmd=['wine',str(tools/'bin/link.exe'),'/nologo','/DLL','/NOENTRY','/LTCG','/NODEFAULTLIB','/OPT:NOICF',
         '/BASE:0x10000000','/MAP:'+win(maps),'/OUT:'+win(image)]
    cmd+=['/EXPORT:'+n for n in EXPORTS];cmd+=[win(p)for p in objects+[data]+libraries];run('link',cmd)
    record=dict(schema_version=1,target_sha256=target,compiler_pins=pins,
        source_inputs={str(p.relative_to(ROOT)):digest(p.read_bytes().replace(b'\r\n',b'\n'))for p in paths},
        builder_sha256=core.sha(Path(__file__)),
        libraries={str(p.relative_to(tools)):core.sha(p)for p in libraries},bindings=bindings,
        commands=commands,objects={p.name:core.sha(p)for p in objects},exports=EXPORTS,
        image_sha256=core.sha(image),map_sha256=core.sha(maps))
    (OUTPUT/'build.json').write_text(json.dumps(record,indent=2)+'\n')
    return image,record
