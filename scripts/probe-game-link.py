#!/usr/bin/env python3
"""Try a WinMain-rooted game link with real providers; not a full source list yet."""
import argparse
import os
from pathlib import Path
import shutil
import struct
import subprocess

import pefile
from linked_pe import comparator, pinned_tools
from linked_png_sdk import inputs as png_libraries
from linked_xiph_sdk import inputs as xiph_libraries

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / 'build/game-link/application'
SOURCES = '''
platform/WinMain.cpp
platform/ApplicationStartupData.cpp
platform/ApplicationLifecycle.cpp
platform/ApplicationBootstrap.cpp
platform/ApplicationMessageLoop.cpp
platform/ApplicationShutdown.cpp
platform/ApplicationWindowMessages.cpp
platform/ApplicationThreadEntries.cpp
platform/ApplicationSceneLifecycle.cpp
platform/ApplicationControlWorker.cpp
platform/ApplicationGraphicsWorker.cpp
platform/SystemUtilities.cpp
engine/D3DBackend.cpp
engine/D3DBackendLifetime.cpp
engine/D3DBackendReset.cpp
engine/D3DBackendListenerRemoval.cpp
engine/RenderModeManager.cpp
engine/RenderModeInitialize.cpp
engine/RenderModeLost.cpp
engine/RenderPrimitives.cpp
engine/RenderStatePolicy.cpp
engine/RenderPairState.cpp
engine/LinePrimitive.cpp
engine/RectanglePrimitive.cpp
engine/SceneManagerRuntime.cpp
engine/SceneFactoryRuntime.cpp
engine/SceneFrameUpdate.cpp
engine/SceneResourceBootstrap.cpp
engine/SceneResourceShutdown.cpp
engine/AngleLookup.cpp
engine/AngleLookupStartup.cpp
ui/RenderSceneConsumers.cpp
ui/ProfileImeWindow.cpp
ui/ProfileMenuControllerState.cpp
ui/PlayerSlotStorage.cpp
ui/ProfileMenuBaseDataLifetime.cpp
ui/ProfileMenuCleanup.cpp
ui/ProfileMenuData.cpp
ui/PlayerSlotProfileLoad.cpp
ui/PlayerSlotColor.cpp
ui/GameConfigProfileStartup.cpp
ui/TextTextureRuntime.cpp
ui/PlayerSlotDeckView.cpp
ui/PlayerSlotDeckSelection.cpp
ui/AsyncSceneLoad.cpp
ui/SceneTransitionState.cpp
ui/SceneFadeOverlay.cpp
ui/Logo.cpp
ui/LoadingScene.cpp
ui/LoadingWatchRenderRuntime.cpp
battle/LoadingWatch.cpp
battle/BattleInputSlotConfig.cpp
battle/BattleSetupSlots.cpp
battle/BattleSceneLifetime.cpp
battle/BattleSceneDerivedCtors.cpp
battle/BattleSceneNetwork.cpp
battle/BattleNetworkUpdate.cpp
ui/SceneConstructorWave.cpp
ui/SceneLifetimeWave.cpp
ui/SceneRenderClusterConstructor.cpp
ui/SceneRenderClusterLifetime.cpp
ui/SceneRenderClusterCleanup.cpp
ui/SceneRenderClusterRuntime.cpp
ui/SceneInterpolationEasing.cpp
ui/SceneInterpolationRuntime.cpp
ui/SceneTimelineLoader.cpp
ui/RenderTimelineList.cpp
ui/RenderTimelineEntry.cpp
ui/RenderTimelineEntryLifetime.cpp
ui/RenderTimelineEntryDestructor.cpp
battle/GameMode.cpp
battle/BattleEffectBootstrap.cpp
battle/BattleBaseEffectLifetime.cpp
battle/EffectResourceLoading.cpp
battle/EffectResourceGroupLifetime.cpp
battle/FighterPatResourceLoading.cpp
battle/PatRecordLifetime.cpp
assets/PatFileReaderOwner.cpp
battle/OutcomeRandom.cpp
ui/ScenarioMatchPreparation.cpp
ui/MatchRuntimeByMode.cpp
ui/MatchModePreparation.cpp
network/NetworkResultBinding.cpp
network/NetworkResultFinalize.cpp
network/NetworkSessionClear.cpp
network/NetworkSession.cpp
network/NetworkWinsockStorage.cpp
network/NetworkWinsockProcess.cpp
network/NetworkWinsockShutdown.cpp
network/NetworkWinsockPeerRemoval.cpp
battle/CharacterPolicyMaps.cpp
battle/ScenarioEventNameResolver.cpp
config/GameConfig.cpp
config/GameConfigDefaults.cpp
config/GameConfigLoad.cpp
config/GameConfigSave.cpp
config/ScoreData.cpp
config/ScoreDataLifetime.cpp
config/ScoreLoad.cpp
config/ScorePersist.cpp
config/ScoreStoryProgress.cpp
config/ScoreDefaults.cpp
ui/ProfileDeckResourceLifetime.cpp
ui/ProfileDeckCommonSpellResources.cpp
ui/Menu.cpp
ui/UiSelectionState.cpp
ui/UiSelectionMenuStack.cpp
ui/UiSceneStateFacades.cpp
ui/ProfileUiTrim.cpp
ui/ProfileUiPop.cpp
ui/ProfileUiSelectionUpdate.cpp
ui/ProfileUiStorage.cpp
ui/ProfileUiInit.cpp
ui/ProfileUiLifecycle.cpp
ui/ProfileUiMenuPresentation.cpp
ui/ProfileMenuShared.cpp
ui/ProfileMenuMessage.cpp
ui/ProfileMessageUpdate.cpp
ui/FileList.cpp
ui/FileListFinalize.cpp
ui/ProfileList.cpp
ui/CreateDefaultProfileForList.cpp
library/UnsignedIntDeque.cpp
input/GlobalInputStateFacade.cpp
battle/CommonSpellStorage.cpp
battle/SpellCardCsvLoad.cpp
battle/SpellCardParser.cpp
battle/SpellDataClear.cpp
battle/SpellRecordLookup.cpp
assets/ReplayCodec.cpp
config/ScoreMusicLookup.cpp
config/DefaultDeckLoader.cpp
ui/ProfileDefaults.cpp
assets/CsvReaderRuntime.cpp
assets/CsvReaderAdvanceRow.cpp
ui/ReplayHeaderVersion.cpp
battle/ScriptCommandRegistry.cpp
battle/ScriptCommandRuntime.cpp
battle/ScriptCommandLifetime.cpp
battle/ScriptFileLoading.cpp
battle/ScriptNextCommand.cpp
battle/EffectSpriteTransforms.cpp
battle/EffectSpriteScaleXYZ.cpp
battle/AnimationSpriteFrame.cpp
ui/SelectObjectTransform.cpp
battle/SpriteRenderFinalizer.cpp
battle/SpriteTextureWrapper.cpp
ui/CNumberNativeProviders.cpp
ui/DesignBaseRender.cpp
ui/DesignObjectBinding.cpp
ui/DesignObjectLookup.cpp
ui/DesignRenderNativeProviders.cpp
ui/ProfileRenderListColorRuntime.cpp
ui/MenuCursor.cpp
ui/MenuCursorBindings.cpp
ui/MenuRenderCursor.cpp
ui/MenuConfigConstructor.cpp
ui/MenuConfigPresentation.cpp
ui/MenuConfigUpdate.cpp
ui/MenuConfigSecondary.cpp
ui/ConfigClose.cpp
ui/MenuMusicRuntime.cpp
ui/MusicListLifetime.cpp
ui/MusicListPopulate.cpp
ui/GuideOverlay.cpp
ui/GuideOverlayUpdate.cpp
ui/MenuSceneData.cpp
ui/Title.cpp
ui/TitleConstructorRuntime.cpp
ui/TitleRender.cpp
ui/TitleUpdateRuntime.cpp
ui/SelectConstructor.cpp
ui/SelectDestructor.cpp
ui/SelectSceneEntry.cpp
ui/SelectSceneUpdate.cpp
ui/SelectUpdateFlow.cpp
ui/SelectStageUpdate.cpp
ui/SelectCharacterUpdate.cpp
ui/SelectCharacterBinding.cpp
ui/SelectRender.cpp
ui/SelectNetworkRuntime.cpp
ui/SceneDerivedSelectLoadingCtors.cpp
input/DirectInputLifetime.cpp
input/DirectInputShutdown.cpp
input/DirectInputStartupData.cpp
input/DirectInputGamepadBootstrap.cpp
input/Input.cpp
input/ReplayStorageConstructor.cpp
input/InputCluster.cpp
input/InputLogical.cpp
input/InputManagerConstructor.cpp
input/InputManagerLifetime.cpp
input/InputMerge.cpp
input/InputPipeline.cpp
input/InputProfileRuntime.cpp
input/InputSelection.cpp
input/InputSelectionInitialization.cpp
input/MenuInputRuntime.cpp
ui/ResultInputRecordAccess.cpp
audio/AudioSchedulerLifecycle.cpp
audio/AudioSchedulerListeners.cpp
audio/AudioSchedulerListenerErase.cpp
audio/DirectSoundDevice.cpp
audio/BgmStreamRuntime.cpp
audio/BgmRuntimeData.cpp
audio/DirectSoundResourceLifetime.cpp
audio/WaveServiceLifetime.cpp
audio/WaveBufferInitialize.cpp
audio/WaveBufferRelease.cpp
audio/WaveMasterGain.cpp
audio/WaveHandlePool.cpp
audio/WaveServiceLoad.cpp
audio/WaveResourceRelease.cpp
audio/WaveHandleGain.cpp
audio/SoundVolumeService.cpp
battle/BattleEvents.cpp
ui/ConfigAudioHelpers.cpp
ui/IndexedEventWaveResources.cpp
audio/BgmService.cpp
audio/BgmServiceInitialize.cpp
audio/BgmServiceLeaves.cpp
audio/BgmServiceLoad.cpp
audio/BgmServiceRuntime.cpp
audio/BgmLoadingWorker.cpp
audio/BgmPlaybackWorker.cpp
audio/BgmPlayback.cpp
audio/BgmTransition.cpp
library/AudioListenerListTidy.cpp
assets/TextureServiceLifetime.cpp
assets/GlyphTransform.cpp
assets/TextureLoaderRuntime.cpp
library/DesignRectangleVector.cpp
library/CsvParserContainers.cpp
library/PackageIndexTreeRotation.cpp
library/ScriptCommandDeque.cpp
library/ScriptCommandTree.cpp
library/ScriptStringAssign.cpp
assets/PackageArchiveStore.cpp
'''.split()


# Each pair is the same target entry point with two comparison source names.
# Match-unit evidence: scene constructor/lifetime waves, render consumers,
# Watch update and battle scene/network units.
LINK_ALIASES = (
    ('?g_main_window@th105@@3PAUHWND__@@A', '?g_bootstrap_window@th105@@3PAUHWND__@@A'),  # 0x00702A1C
    ('?get_network_session@th105@@YAPAVNetworkSessionSceneControl@1@XZ',
     '?get_network_session@th105@@YAPAUCNetworkBase@1@XZ'),  # 0x0043B090
    ('??0SceneRenderClusterOwner93@th105@@QAE@XZ',
     '??0SceneRenderCluster@th105@@QAE@XZ'),  # 0x0041F120
    ('??1SceneRenderClusterOwner93@th105@@QAE@XZ',
     '??1SceneRenderCluster@th105@@QAE@XZ'),  # 0x0041F1F0
    ('??1SceneRenderCluster93@th105@@QAE@XZ',
     '??1SceneRenderCluster@th105@@QAE@XZ'),  # 0x0041F1F0
    ('?initialize@SceneRenderClusterOwner93@th105@@QAEXXZ',
     '?register_builtin_commands@SceneRenderCluster@th105@@QAEXXZ'),  # 0x00453BC0
    ('?load_script@SceneRenderClusterOwner93@th105@@QAEXPBD@Z',
     '?load_script@SceneRenderCluster@th105@@QAE_NPBD@Z'),  # 0x004540F0; caller discards result
    ('?cleanup@SceneRenderCluster93@th105@@QAEXXZ',
     '?cleanup_452e60@SceneRenderCluster@th105@@QAEXXZ'),  # 0x00452E60
    ('?render@EndingRenderCluster93@th105@@QAEXXZ',
     '?render@SceneRenderCluster@th105@@QAEXXZ'),  # 0x00450FC0
    ('?g_scene_renderer@th105@@3PAUBattleSceneRendererView@1@A',
     '?g_scene_renderer@th105@@3PAUSceneRendererView@1@A'),  # 0x006FBCA4
    ('?g_scene_renderer@th105@@3PAUBattleNetworkUpdateRenderer@1@A',
     '?g_scene_renderer@th105@@3PAUSceneRendererView@1@A'),  # 0x006FBCA4
    ('_is_menu_initial_press', '?is_menu_initial_press@th105@@YA_NE_N00@Z'),  # 0x0043ABD0
    ('?configure_session_input_slots@LoadingPlayer2InputView@th105@@QAEXCC@Z',
     '?configure_session_input_slots@BattleInputSlotConfigView@th105@@QAEXCC@Z'),  # 0x0042C4D0
    ('?configure_watch_player_42bc40@LoadingPlayer2InputView@th105@@QAEXCPAUMatchSetup@2@@Z',
     '?configure_watch_player_42bc40@BattleInputGate@th105@@QAEXCPAUMatchSetup@2@@Z'),  # 0x0042BC40
)


def win(path):
    return 'Z:' + str(path).replace('/', '\\')


def run(tool, args, name):
    response = OUT / f'{name}.rsp'
    log = OUT / f'{name}.log'
    response.write_bytes(('\r\n'.join(subprocess.list2cmdline([a]) for a in args) + '\r\n').encode('ascii'))
    env = {k: v for k, v in os.environ.items() if k not in (
        'CL', '_CL_', 'LINK', '_LINK_', 'INCLUDE', 'LIB', 'LIBPATH', 'WINEPREFIX', 'WINEARCH')}
    with log.open('wb') as stream:
        status = subprocess.run([str(ROOT / 'scripts/shared_runtime.py'), 'wine', '--',
                                 str(tool), '@' + win(response)], cwd=ROOT, env=env,
                                stdout=stream, stderr=subprocess.STDOUT, timeout=180).returncode
    print(f'{name}: {status} ({log.relative_to(ROOT)})', flush=True)
    return status


def write_game_resources(path):
    """Write the attested target's icon group and manifest as linker data."""
    target = comparator()
    target.verify_target()
    pe = pefile.PE(str(target.TARGET))
    blob = bytearray(struct.pack('<IIHHHHIHHII', 0, 32, 0xffff, 0, 0xffff, 0, 0, 0, 0, 0, 0))
    for kind in pe.DIRECTORY_ENTRY_RESOURCE.entries:
        for resource in kind.directory.entries:
            for language in resource.directory.entries:
                data = language.data.struct
                payload = pe.get_data(data.OffsetToData, data.Size)
                if len(payload) != data.Size:
                    raise ValueError('truncated game resource')
                blob += struct.pack('<IIHHHHIHHII', len(payload), 32,
                                    0xffff, kind.id, 0xffff, resource.id,
                                    0, 0x1030, language.id, 0, 0)
                blob += payload + b'\0' * (-len(payload) % 4)
    path.write_bytes(blob)


def write_battle_effect_source(path):
    # This is the compiled D3DX effect payload, not x86 code. The scene
    # initializer passes its exact address and size to D3DXCreateEffect.
    target = comparator()
    target.verify_target()
    effect = target.target_bytes(0x006C69C0, 0xAC8)
    if len(effect) != 0xAC8 or effect[:4] != b'\x01\x09\xff\xfe':
        raise ValueError('invalid native D3DX effect payload')
    initializer = ',\n'.join(', '.join(f'0x{b:02x}' for b in effect[i:i + 16])
                             for i in range(0, len(effect), 16))
    path.write_text('namespace th105 {\n'
                    'extern const unsigned char battle_effect_program[0xac8] = {\n' +
                    initializer + '\n};\n}\n', encoding='ascii')


def build_dx_imports(dlltool):
    # GNU long import members can make VC8 emit an empty import table. Use
    # short COFF members with undecorated DLL exports and stdcall COFF names.
    imports = {
        'd3d9': ['Direct3DCreate9@4'],
        'd3dx9_33': ['D3DXCreateEffect@36', 'D3DXCreateTexture@32',
                     'D3DXVec2Hermite@24', 'D3DXVec2Normalize@8'],
    }
    libraries = []
    for dll, entries in imports.items():
        definition = OUT / f'{dll}.def'
        library = OUT / f'{dll}.lib'
        definition.write_text(f'LIBRARY {dll}.dll\nEXPORTS\n' + '\n'.join(entries) + '\n', encoding='ascii')
        subprocess.run([dlltool, '-m', 'i386', '-k', '-d', str(definition), '-l', str(library)],
                       check=True, timeout=30)
        libraries.append(library)
    return libraries


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--dx-lib-dir', type=Path, default=Path('/usr/i686-w64-mingw32/lib'),
                        help='directory with x86 MinGW DirectInput data and GUID archives')
    parser.add_argument('--dlltool', default=shutil.which('llvm-dlltool') or shutil.which('llvm-dlltool-18'),
                        help='LLVM dlltool used to generate VC8-compatible Direct3D import libraries')
    args = parser.parse_args()
    if not args.dlltool:
        parser.error('install LLVM dlltool or supply --dlltool')
    dx_libs = [args.dx_lib_dir.resolve() / f'lib{name}.a' for name in ('dinput8', 'dxguid')]
    for lib in dx_libs:
        if not lib.is_file():
            parser.error(f'missing x86 import library: {lib}')
    msvc, _ = pinned_tools(static=True)
    sdk = msvc / 'PlatformSDK'
    sources = [ROOT / 'src' / source for source in SOURCES]
    includes = [ROOT / 'src', ROOT / 'src/ui', msvc / 'include', sdk / 'Include', ROOT / 'third_party/zlib-1.2.3']
    objects = OUT / 'obj'
    objects.mkdir(parents=True, exist_ok=True)
    image = OUT / 'th105-game.exe'
    image.unlink(missing_ok=True)
    dx_libs.extend(build_dx_imports(args.dlltool))
    resources = OUT / 'th105.res'
    write_game_resources(resources)
    effect_source = OUT / 'battle_effect_program.cpp'
    write_battle_effect_source(effect_source)
    sources.append(effect_source)
    code = run(msvc / 'bin/cl.exe', [
        '/nologo', '/c', '/O2', '/GL', '/Gy', '/GS', '/GR', '/EHsc', '/MT',
        '/DTH105_BATTLE_THREAD_RUNTIME_ELSEWHERE', '/DTH105_CRITICAL_SECTION_RUNTIME_ELSEWHERE',
        '/DTH105_DESIGN_LOOKUP_ELSEWHERE', '/DTH105_TEXTURE_LOADER_ELSEWHERE',
        '/DTH105_SCRIPT_LIFETIME_ELSEWHERE', '/DTH105_WAVE_MERGED', '/DTH105_ARCHIVE_READER_ELSEWHERE',
        '/DTH105_RESOURCE_TOKEN_MANAGER_EXTERNAL', '/DTH105_DS_BUFFER_ELSEWHERE',
        '/DTH105_BGM_RUNTIME_ELSEWHERE', '/DTH105_PAT_RECORD_LIFETIME_ELSEWHERE',
        '/DTH105_INPUT_SELECTION_RUNTIME_ELSEWHERE', '/DTH105_MENU_CURSOR_BINDINGS_ELSEWHERE',
        *('/I' + win(p) for p in includes), '/Fo' + win(objects) + '\\', *(win(p) for p in sources),
    ], 'compile')
    if code:
        return code
    png = png_libraries({'link_png_sdk': True, 'link_runtime': 'static'}, image, generate=True)
    xiph = xiph_libraries({'link_xiph_sdk': True, 'link_runtime': 'static'}, image, generate=True)
    return run(msvc / 'bin/link.exe', [
        '/nologo', '/LTCG', '/SUBSYSTEM:WINDOWS', '/MACHINE:X86', '/BASE:0x400000', '/OPT:REF', '/MANIFEST:NO',
        '/MAP:' + win(image.with_suffix('.map')), '/OUT:' + win(image),
        '/LIBPATH:' + win(msvc / 'lib'), '/LIBPATH:' + win(sdk / 'Lib'),
        *(win(objects / (p.stem + '.obj')) for p in sources), win(resources),
        'Kernel32.Lib', 'User32.Lib', 'Gdi32.Lib', 'WinMM.Lib', 'Shell32.Lib', 'Ole32.Lib',
        'OleAut32.Lib', 'Imm32.Lib', 'AdvAPI32.Lib', 'WS2_32.Lib', 'WinINet.Lib',
        *(win(p) for p in dx_libs), *(win(ROOT / entry['path']) for entry in png + xiph),
        *(f'/ALTERNATENAME:{view}={owner}' for view, owner in LINK_ALIASES),
    ], 'link')


if __name__ == '__main__':
    raise SystemExit(main())
