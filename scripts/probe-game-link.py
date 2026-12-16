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
ui/SharedSceneBootstrap.cpp
ui/SceneManagerStorage.cpp
ui/SceneManagerBootstrap.cpp
ui/SharedSceneTeardown.cpp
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
ui/EndingUpdateRuntime.cpp
battle/StoryEndingRuntime.cpp
battle/StoryPageLoad.cpp
battle/ScenarioAdvance.cpp
battle/ScenarioRuntime.cpp
battle/ScenarioResultRuntime.cpp
battle/ScenarioResultConstructor.cpp
battle/ScenarioResultUpdate.cpp
battle/ScenarioTextEntryLifetime.cpp
battle/ScenarioTextEntryRelease.cpp
battle/ScenarioRenderEntryFade.cpp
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
battle/EffectManagerLifetime.cpp
battle/EffectManagerSpawn.cpp
battle/EffectManagerVirtuals.cpp
battle/EffectObjectManagerBase.cpp
battle/InfoEffectObjectManagerBase.cpp
battle/EffectObjectManagerTrackedList.cpp
battle/EffectObjectManagerRelease.cpp
battle/EffectHandlePoolAcquire.cpp
battle/WeatherEffectPoolAcquire.cpp
battle/EffectAnimationSequenceVirtuals.cpp
battle/InfoEffectManager.cpp
battle/InfoEffectVisual.cpp
battle/InfoEffectUpdate.cpp
battle/WeatherEffectActionEntry.cpp
battle/WeatherEffectUpdate.cpp
battle/EffectObjectActionEntry.cpp
battle/EffectObjectUpdate.cpp
battle/CollisionList.cpp
battle/SystemEffectTrackedRelease.cpp
battle/BattleSetupStateStorage.cpp
battle/BattleSetupStateHelpers.cpp
battle/SharedBattlePhase.cpp
battle/ActionStateLeafSetters.cpp
battle/SystemEffectManagerSpawn.cpp
battle/SystemEffectTrackedAcquire.cpp
battle/SystemEffectTrackedUpdate.cpp
battle/SystemEffectPoolAcquire.cpp
battle/SystemEffectObject.cpp
battle/BattleSetup.cpp
battle/BattleInputConsume.cpp
battle/BattleInputControlQueue.cpp
battle/BattleInputQueue.cpp
battle/BattleInputReady.cpp
battle/BattleInputState.cpp
battle/BattleControlCollect.cpp
battle/BattlePhaseBlockRuntime.cpp
battle/BattlePhaseBlockLifetime.cpp
battle/StoryLoadRuntime.cpp
battle/StoryScriptRuntime.cpp
battle/ScenarioEventParser.cpp
battle/ScenarioDataLifetime.cpp
battle/ScenarioCommandUpdate.cpp
battle/ScenarioRender.cpp
battle/ScenarioResultLifetime.cpp
battle/ScenarioCharacterInstall.cpp
battle/ScenarioListFadeUpdate.cpp
battle/ScenarioLabelSelection.cpp
battle/BattleManagerBaseLifetime.cpp
battle/BattleManagerSceneLifetime.cpp
battle/BattleManagerVirtuals.cpp
battle/BattleManagerSetup.cpp
battle/BattleManagerDispatcher.cpp
battle/BattleManagerTransition.cpp
battle/BattleManagerPreReset.cpp
battle/BattleManagerEventTimer.cpp
battle/BattleManagerArcade.cpp
battle/BattleManagerArcadeSetup.cpp
battle/BattleManagerArcadePost.cpp
battle/BattleManagerArcadeTransition.cpp
battle/BattleManagerStory.cpp
battle/BattleControllerRuntime.cpp
battle/BattleControllerSetup.cpp
battle/BattleDispatcher.cpp
battle/BattleRoundResolution.cpp
battle/BattleRoundTransition.cpp
battle/BattleRoundInitialization.cpp
battle/BattlePairInitialization.cpp
battle/BattleStageMusic.cpp
battle/BattleObjectManagerReset.cpp
battle/BattleTransitionPhase5.cpp
battle/BattlePhaseWrappers.cpp
battle/BattlePresentationPhase.cpp
battle/FighterPhases.cpp
battle/FighterResets.cpp
battle/FighterPosition.cpp
battle/FighterFacing.cpp
battle/FighterState.cpp
battle/FighterCommonUpdate.cpp
battle/FighterCommonUpdateHelpers.cpp
battle/FighterContinuity.cpp
battle/FighterCpuInputRuntime.cpp
battle/FighterInputRuntime.cpp
battle/FighterRoundTransition.cpp
battle/FighterScriptedInputRuntime.cpp
battle/CharacterStageBgmLookup.cpp
battle/PairEmbeddedMode.cpp
battle/EventEffectRecordLookup.cpp
battle/EventSubobject130.cpp
battle/PostSequenceTransition.cpp
battle/SpellRuntime.cpp
battle/SpellDataRuntime.cpp
battle/SpellDataShuffle.cpp
battle/SpellDataInputSetup.cpp
battle/SpellDisplayCallback.cpp
battle/FighterSequenceFinalize.cpp
battle/FighterSequenceEffect.cpp
config/ScoreObservations.cpp
config/ScoreSequenceResult.cpp
battle/ScenarioStringDispatch.cpp
battle/ScenarioTransitionConsume.cpp
battle/HitEffects.cpp
battle/HitCounters.cpp
battle/BodyCollision.cpp
battle/Collision.cpp
battle/CollisionPhase.cpp
battle/CollisionPreparation.cpp
battle/Family1Clashes.cpp
battle/Family2Dispatch.cpp
battle/CandidateFighterResolver.cpp
battle/FloatCollisionExtents.cpp
battle/ForwardedHitQuantity.cpp
battle/ObjectResponses.cpp
battle/GeneralHitResolver.cpp
battle/OutcomePaths.cpp
battle/GroupAPairCollision.cpp
battle/GroupBPairCollision.cpp
battle/GeometryGroups.cpp
battle/HitGeometry.cpp
battle/HitQuantities.cpp
battle/HitScalars.cpp
battle/HitScratch.cpp
battle/HitScratchEntry.cpp
battle/OutcomeSelector.cpp
battle/TerminalOutcomes.cpp
battle/CandidateOutcomes.cpp
battle/HitDetection.cpp
input/LocalPracticeBattleControls.cpp
input/PracticeBattlePolicy.cpp
characters/FighterStateHelpers.cpp
characters/AnimationSequenceDispatch.cpp
battle/FighterPhaseContextLifetime.cpp
battle/FighterPhaseInitialization.cpp
battle/FighterPhaseSlotBegin.cpp
battle/FighterPhaseContextRuntime.cpp
battle/FighterPhaseRenderState.cpp
battle/FighterEmbeddedStateRuntime.cpp
battle/BattleRenderHelpers.cpp
battle/BattleBackgroundLayout.cpp
battle/BattleObjectManagerRuntime.cpp
battle/BattleObjectRenderTail.cpp
battle/BattleObjectDispatch.cpp
battle/BattleObjectStage.cpp
battle/BackgroundBaseLifetime.cpp
battle/BackgroundDerivedRuntime.cpp
battle/BackgroundInitializeCommon.cpp
battle/BackgroundTransitionRuntime.cpp
battle/BackgroundRuntime.cpp
battle/BG02Constructor.cpp
battle/BG02Phase10.cpp
battle/BG04Constructor.cpp
battle/BG04Phase.cpp
battle/BG16Constructor.cpp
battle/BG16Phase08.cpp
battle/BG16Phase0C.cpp
battle/EventEffectState.cpp
battle/EventEffectStateLifetime.cpp
battle/EventEffectStateRuntime.cpp
battle/EventEffectRuntimeInitialize.cpp
battle/EventEffectBackgroundRuntime.cpp
battle/WeatherEmission.cpp
battle/EffectGlobalForwarders.cpp
battle/InfoEffectEmitter.cpp
battle/InfoManagerBaseLifetime.cpp
battle/InfoManagerNormalLifetime.cpp
battle/InfoManagerStoryLifetime.cpp
battle/InfoManagerResources.cpp
battle/InfoManagerStoryResources.cpp
battle/InfoManagerBaseBinding.cpp
battle/InfoManagerStoryBinding.cpp
battle/InfoManagerRuntime.cpp
battle/InfoManagerNormalRender.cpp
battle/InfoComboResourceLoad.cpp
battle/InfoComboResourceRelease.cpp
battle/InfoComboRuntime.cpp
battle/InfoShortRecordBinding.cpp
battle/InfoShortRecordRuntime.cpp
battle/InfoLongRecordBinding.cpp
battle/InfoLongRecordRuntime.cpp
battle/BattleInfoRecord.cpp
battle/BattleInfoRecordF8Lifetime.cpp
battle/BattleInfoRecordEffectRuntime.cpp
battle/BattleInfoGaugeRuntime.cpp
battle/BattleInfoRecordRender.cpp
battle/BattleInfoRecordUpdate.cpp
battle/StoryInfoRecordUpdate.cpp
battle/SequenceAccess.cpp
battle/FighterLandingTransition.cpp
battle/FighterGates.cpp
battle/StageGeometry.cpp
characters/CHandleManagerEx.cpp
characters/AnimationSequenceVirtuals.cpp
characters/AnimationSequenceFinalize.cpp
characters/CharacterConstructor.cpp
characters/CharacterDestructor.cpp
characters/CharacterExLifetime.cpp
characters/CharacterSpellResourceClear.cpp
characters/FighterMovementActionState.cpp
characters/FighterCommandFlagsRuntime.cpp
characters/FighterSystemCommandRuntime.cpp
characters/FighterSparseResetRuntime.cpp
characters/FighterOwnedObjectSpawn.cpp
battle/AttackObject.cpp
battle/FighterCutinLifetime.cpp
battle/FighterInitialization.cpp
battle/FighterInputSnapshotResetRuntime.cpp
battle/FighterRender.cpp
battle/FighterSharedUpdate40.cpp
battle/FighterTextureState.cpp
battle/SharedEventStateForwarder.cpp
characters/CharacterObjectRuntime.cpp
battle/FighterPatResourceLoading.cpp
battle/FighterResourceInitialization.cpp
battle/SpellDataLoadSelector.cpp
battle/SpellCsvWrappers.cpp
battle/SpellCsvFilteredParser.cpp
battle/SpellDataFinalize.cpp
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
input/InputActiveSourceFacade.cpp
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
battle/AnimationSpriteUv.cpp
battle/AnimationRenderMain.cpp
battle/AnimationRenderTransforms.cpp
battle/AnimationRenderColor.cpp
battle/AnimationAuxiliaryRender.cpp
battle/SpriteRenderEffects.cpp
battle/SpriteRenderLumaAlpha.cpp
ui/SelectObjectTransform.cpp
battle/SpriteRenderFinalizer.cpp
battle/SpriteTextureWrapper.cpp
ui/CNumberNativeProviders.cpp
ui/DesignBaseRender.cpp
ui/DesignObjectBinding.cpp
ui/DesignObjectLookup.cpp
ui/DesignTree.cpp
ui/DesignRenderNativeProviders.cpp
ui/ProfileRenderListColorRuntime.cpp
ui/MenuCursor.cpp
ui/MenuCursorBindings.cpp
ui/MenuRenderCursor.cpp
ui/MenuConfigConstructor.cpp
ui/MenuConfigPresentation.cpp
ui/MenuConfigUpdate.cpp
ui/MenuConfigSecondary.cpp
ui/BattleMenuConstructor.cpp
ui/BattleMenuUpdate.cpp
ui/BattleMenuRender.cpp
ui/MenuPracticeConstructor.cpp
ui/MenuPracticeRuntime.cpp
ui/MenuPracticeUpdate.cpp
ui/ProfileKeyConfigRuntime.cpp
ui/ProfileKeyCapture.cpp
ui/ProfileSubmenuLifetime.cpp
ui/ProfileCharacterSelectConstructor.cpp
ui/ProfileCharacterSelectRender.cpp
ui/ProfileCharacterSelectUpdate.cpp
ui/ProfileCharacterSelectPreview.cpp
ui/SelectScenarioCtor.cpp
ui/SelectScenario.cpp
ui/SelectScenarioHooks.cpp
ui/SelectScenarioPreview.cpp
ui/SelectScenarioFlow.cpp
ui/SelectScenarioRender.cpp
ui/MenuSelect.cpp
ui/MenuSelectPlayer.cpp
ui/MenuSelectPrimary.cpp
ui/MenuContinueEndLifetime.cpp
ui/MenuContinueEndRuntime.cpp
ui/MenuEndInitialization.cpp
ui/ContinueReplaySave.cpp
ui/ConnectConfigFile.cpp
config/ScoreDisplayName.cpp
battle/BattleContinueRoundReset.cpp
battle/SharedEventState.cpp
battle/BattleInputRecordingSave.cpp
battle/FixedSlotEnvelope.cpp
battle/FixedSlotEnvelopeSerialize.cpp
battle/ReplayFilename.cpp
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

    ('?g_scene_renderer@th105@@3PAUSceneRendererView@1@A',
     '?g_scene_renderer@th105@@3PAUCBattleManagerBase@1@A'),  # 0x006FBCA4
    ('?g_scene_renderer@th105@@3PAUBattleSceneRendererView@1@A',
     '?g_scene_renderer@th105@@3PAUCBattleManagerBase@1@A'),  # 0x006FBCA4
    ('?g_scene_renderer@th105@@3PAUBattleNetworkUpdateRenderer@1@A',
     '?g_scene_renderer@th105@@3PAUCBattleManagerBase@1@A'),  # 0x006FBCA4
    ('?g_scene_renderer@th105@@3PAUSceneRendererFighterPairView@1@A',
     '?g_scene_renderer@th105@@3PAUCBattleManagerBase@1@A'),  # 0x006FBCA4
    ('?g_scene_renderer@th105@@3PAUNormalSceneRendererProfileView@1@A',
     '?g_scene_renderer@th105@@3PAUCBattleManagerBase@1@A'),  # 0x006FBCA4
    # The Story vtable shares two Normal slots. The other entries below use
    # the established Story receiver layout in BattleController.hpp.
    ('?prepare_battle_setup_472110@CBattleManagerStory@th105@@UAEXPAUMatchSetup@2@@Z',
     '?initialize_or_transition_46fe80@BattleController@th105@@QAEXPAUMatchSetup@2@@Z'),  # 0x00470880
    ('?dispatch_battle_state_frame_472b20@CBattleManagerStory@th105@@UAEHXZ',
     '?dispatch_battle_state_frame_470940@BattleController@th105@@QAEHXZ'),  # 0x00471340
    ('?run_full_pipeline_471630@CBattleManagerStory@th105@@UAEHXZ',
     '?run_full_pipeline_471630@CBattleManager@th105@@UAEHXZ'),  # 0x00471630
    ('?constant_one_471920@CBattleManagerStory@th105@@UAEHXZ',
     '?constant_one_471920@CBattleManager@th105@@UAEHXZ'),  # 0x00471920
    ('?mark_terminal_pending_if_state_not_3_472490@CBattleManagerStory@th105@@UAEXPAUFighter@2@@Z',
     '?publish_fighter_terminal_effect_470300@BattleController@th105@@QAEXPAUFighter@2@@Z'),  # 0x00470D00
    ('?post_pipeline_slot_30@CBattleManagerStory@th105@@UAEXXZ',
     '?advance_round_resolution_470360@BattleController@th105@@QAEXXZ'),  # 0x00470D60
    ('?transition_slot_34@CBattleManagerStory@th105@@UAEXH@Z',
     '?dispatch_round_phase_34@BattleController@th105@@UAEXH@Z'),  # 0x00470F00
    ('?pre_reset_slot_40@CBattleManagerStory@th105@@UAEXXZ',
     '?initialize_round_state_4701c0@BattleController@th105@@QAEXXZ'),  # 0x00470BC0
    ('?prepare_match_roster_470060@CBattleManagerStory@th105@@QAEXXZ',
     '?prepare_match_roster_470060@BattleController@th105@@QAEXXZ'),  # 0x00470A60
    ('?run_global_action_owned_phase_view@CBattleManager@th105@@QAEXXZ',
     '?run_global_fighter_action_owned_object_phase@th105@@YAXXZ'),  # 0x0046AF90
    ('?run_global_action_owned_phase_view@CBattleManagerStory@th105@@QAEXXZ',
     '?run_global_fighter_action_owned_object_phase@th105@@YAXXZ'),  # 0x0046AF90
    ('?run_global_position_status_timer_phase_view@CBattleManager@th105@@QAEXXZ',
     '?run_global_fighter_position_status_timer_phase@th105@@YAXXZ'),  # 0x0046AFA0
    ('?run_global_position_status_timer_phase_view@CBattleManagerStory@th105@@QAEXXZ',
     '?run_global_fighter_position_status_timer_phase@th105@@YAXXZ'),  # 0x0046AFA0
    ('?run_post_update_callbacks_view@CBattleManagerStory@th105@@QAEXXZ',
     '?run_post_update_callbacks_and_global_state@th105@@YIXPAX@Z'),  # 0x0046AFB0
    ('?resolve_fighter_body_collision@CBattleManager@th105@@QAEXXZ',
     '?resolve_fighter_body_collision@CollisionContext@th105@@QAEXXZ'),  # 0x0046CCA0
    ('?resolve_fighter_body_collision@CBattleManagerStory@th105@@QAEXXZ',
     '?resolve_fighter_body_collision@CollisionContext@th105@@QAEXXZ'),  # 0x0046CCA0
    ('?run_attack_projectile_collision_phase@CollisionContext@th105@@QAEXXZ',
     '?run_attack_projectile_collision_phase@CollisionPhase@th105@@QAEXXZ'),  # 0x0046DFF0
    ('?dispatch_family1_object_clashes@CollisionPhase@th105@@QAEXXZ',
     '?dispatch_family1_object_clashes@ClashContext@th105@@QAEXXZ'),  # 0x0046DD40
    ('?dispatch_family2_against_family1@CollisionPhase@th105@@QAEXXZ',
     '?dispatch_family2_against_family1@CollisionContext@th105@@QAEXXZ'),  # 0x0046DB30
    ('?resolve_attack_candidate_against_fighter@CollisionPhase@th105@@QAEXPAXPAUPhaseFighter@2@@Z',
     '?resolve_attack_candidate_against_fighter@CollisionContext@th105@@QAEXPAUAttackCandidate@2@PAUFighter@2@@Z'),  # 0x0046DA10
    ('?resolve_group_b_object_clash@ClashContext@th105@@QAEXPAX0@Z',
     '?resolve_group_b_object_clash@CollisionContext@th105@@QAEXPAUCollisionObject@2@0@Z'),  # 0x0046CA80
    ('?apply_deferred_counter_558@PhaseFighter@th105@@QAEXF@Z',
     '?apply_deferred_counter_558@Fighter@th105@@QAEXF@Z'),  # 0x0045D510
    ('?process_fighter_transient_status@th105@@YIXPAX@Z',
     '?process_fighter_transient_status@th105@@YIXPAUFighter@1@@Z'),  # 0x0045E3D0
    ('?step@FighterEmbeddedState3d0@th105@@QAEXXZ',
     '?step_4652f0@FighterEmbeddedState3d0Runtime@th105@@QAEXXZ'),  # 0x004652F0
    ('?dispatch_action_indexed_event@FighterIndexedEventDispatchView@th105@@QAEXI@Z',
     '?dispatch_indexed_event_member@FighterLandingTransitionView@th105@@QAEXI@Z'),  # 0x004359F0
    ('?g_battle_object_manager@th105@@3PAUBattleObjectManagerPairView@1@A',
     '?g_battle_object_manager@th105@@3PAUBattleObjectManager@1@A'),  # 0x006FBCA0
    ('?g_wave_handle_service@th105@@3UOpaqueWaveHandleService@1@A',
     '?g_wave_service_lifetime@th105@@3UWaveServiceLifetime@1@A'),  # 0x00702288
    ('?dispatch_wave_handle@OpaqueWaveHandleService@th105@@QAEXI@Z',
     '?dispatch_wave_handle@WaveServiceLifetime@th105@@QAEXI@Z'),  # 0x00401D50
    ('?get_network_session_for_control_collect@th105@@YAPAUCNetworkBase@1@XZ',
     '?get_network_session@th105@@YAPAUCNetworkBase@1@XZ'),  # 0x0043B090
    ('?is_menu_control_pressed@th105@@YAEEEEE@Z',
     '?is_menu_initial_press@th105@@YA_NE_N00@Z'),  # 0x0043ABD0; AL return
    ('?select_deck@PracticePlayerSlotView@th105@@QAEXE@Z',
     '?select_deck@PlayerSlotRecord@th105@@QAEXC@Z'),  # 0x004313B0; slot byte
    ('?reset_fighter_fields_6bc_728@th105@@YIXPAX@Z',
     '?reset_fighter_fields_6bc_728@th105@@YIXPAUCollisionContext@1@@Z'),  # 0x0046AFF0
    ('?reset_fighter_fields_6bc_728_view@CBattleManagerStory@th105@@QAEXXZ',
     '?reset_fighter_fields_6bc_728@th105@@YIXPAUCollisionContext@1@@Z'),  # 0x0046AFF0
    ('?reset_fighter_fields_6b4_728@th105@@YIXPAX@Z',
     '?reset_fighter_fields_6b4_728@th105@@YIXPAUCollisionContext@1@@Z'),  # 0x0046B080
    ('?reset_fighter_fields_6b4_728_view@CBattleManagerStory@th105@@QAEXXZ',
     '?reset_fighter_fields_6b4_728@th105@@YIXPAUCollisionContext@1@@Z'),  # 0x0046B080
    ('?refresh_roster_state_471470@BattleRendererSetupView@th105@@QAEXXZ',
     '?refresh_roster_state_471ec0@CInfoManagerStory@th105@@QAEXXZ'),  # 0x00471EC0
    ('?update_after_sequence_consume_4712b0@PostSequenceContextView@th105@@QAEXXZ',
     '?bind_story_values_471d00@CInfoManagerStory@th105@@QAEXXZ'),  # 0x00471D00
    ('?update_global_battle_setup_state_first@th105@@YIXPAX@Z',
     '?update_first@GlobalBattlePairState@th105@@QAEXXZ'),  # 0x00426BB0
    ('?update_global_battle_setup_state_second@th105@@YIXPAX@Z',
     '?update_second@GlobalBattlePairState@th105@@QAEXXZ'),  # 0x00426DF0
    ('?g_global_battle_setup_state@th105@@3PAEA',
     '?g_global_battle_setup_state@th105@@3UGlobalBattlePairState@1@A'),  # 0x006FBCC0
    ('?g_pair_mode_primary@th105@@3HA', '?g_fighter_state_4b8_default@th105@@3HA'),  # 0x006FA880
    ('?g_battle_input_gate@th105@@3PAUBattleInputGate@1@A',
     '?g_pair_input_state@th105@@3PAUPairInputState@1@A'),  # 0x006FA888
    ('?g_battle_input_gate@th105@@3PAUPresentationInputView@1@A',
     '?g_pair_input_state@th105@@3PAUPairInputState@1@A'),  # 0x006FA888
    ('?g_battle_input_gate@th105@@3PAUPracticeBattlePolicyView@1@A',
     '?g_pair_input_state@th105@@3PAUPairInputState@1@A'),  # 0x006FA888
    ('?g_scene_renderer@th105@@3PAULocalPracticeSceneView@1@A',
     '?g_scene_renderer@th105@@3PAUCBattleManagerBase@1@A'),  # 0x006FBCA4
    ('?g_scene_renderer@th105@@3PAUPracticeSceneView@1@A',
     '?g_scene_renderer@th105@@3PAUCBattleManagerBase@1@A'),  # 0x006FBCA4
    ('?update_428260@PresentationInputView@th105@@QAEXXZ',
     '?update_428260@PracticeBattlePolicyView@th105@@QAEXXZ'),  # 0x00428260
    ('?configure_session_input@BattleInputGate@th105@@QAEXCH@Z',
     '?configure_session_input_slots@BattleInputSlotConfigView@th105@@QAEXCC@Z'),  # 0x0042C4D0; low byte
    ('?poll_synchronized_input_4708b0@BattleInputGate@th105@@QAEEXZ',
     '?is_ready_4712b0@BattleInputReadyView@th105@@QAEEXZ'),  # 0x004712B0
    ('?queue_control_word@BattleInputGate@th105@@QAEXG@Z',
     '?queue_control_word@BattleInputGateQueueView@th105@@QAEXI@Z'),  # 0x0042B270; low word
    ('?push_back@ShortDeque8@th105@@QAEPAFPBF@Z',
     '?push_back@?$deque@FV?$allocator@F@std@@@std@@QAEXABF@Z'),  # 0x0042AA90; return unused
    ('?update_scripted_input_state_462e20@Fighter@th105@@QAEXXZ',
     '?update@ScriptedInputView@th105@@QAEXXZ'),  # 0x00463E40
    ('?reset_transition_counters_45e010@FighterTransitionView@th105@@QAEXXZ',
     '?reset_fighter_round_counters_45f610@th105@@YIXPAUFighter@1@@Z'),  # 0x0045F610
    ('?add_clamped_counts_4531a0@PhaseTallyView@th105@@QAEXHHH@Z',
     '?add_nonnegative@ScenarioResultResource@th105@@QAEXHHH@Z'),  # 0x004547E0
    ('?consume_transition_code_458d90@ScenarioTransitionView@th105@@QAEHXZ',
     '?consume_transition_code_458d90@ScenarioTransitionConsumeView@th105@@QAEHXZ'),  # 0x0045A360
    ('?install_menu_object_thunk@th105@@YAXPAX@Z',
     '?install_menu_object@th105@@YAXPAX@Z'),  # 0x0043B0F0
    ('??0CMenuBattleDispatchView@th105@@QAE@PAUCBattleManager@1@@Z',
     '??0CMenuBattle@th105@@QAE@PAUCBattleManagerBase@1@@Z'),  # 0x00440B50
    ('??0SceneExitTransition@th105@@QAE@PAUBattleController@1@@Z',
     '??0CMenuBattle@th105@@QAE@PAUCBattleManagerBase@1@@Z'),  # 0x00440B50
    ('??0CMenuPracticeDispatchView@th105@@QAE@PAUCBattleManager@1@@Z',
     '??0CMenuPractice@th105@@QAE@PAUPracticeOwnerView@1@@Z'),  # 0x00446170
    ('??0CMenuEndDispatchView@th105@@QAE@PAUCBattleManager@1@@Z',
     '??0CMenuEnd@th105@@QAE@PAX@Z'),  # 0x00445100
    ('??0CMenuEndArcadeDispatchView@th105@@QAE@PAUCBattleManager@1@@Z',
     '??0CMenuEnd@th105@@QAE@PAX@Z'),  # 0x00445100
    ('??0EndMenu@th105@@QAE@PAUBattleController@1@@Z',
     '??0CMenuEnd@th105@@QAE@PAX@Z'),  # 0x00445100
    ('??0ContinueMenu@th105@@QAE@PAUBattleController@1@@Z',
     '??0CMenuContinue@th105@@QAE@PAX@Z'),  # 0x00444E80
    ('?message_result@CMenuBattle@th105@@AAEHXZ', '_update_profile_message'),  # 0x0043F6E0
    ('?confirmation_result@CMenuBattle@th105@@AAEHXZ', '_update_profile_confirmation'),  # 0x0043F870
    ('?hide_profile_message_43f8d0@CMenuEnd@th105@@AAEXXZ',
     '?hide_profile_message@th105@@YAXXZ'),  # 0x0043F8D0; receiver unused
    ('?g_practice_settings@th105@@3PAUPracticeBattleSettingsView@1@A',
     '?g_pair_input_state@th105@@3PAUPairInputState@1@A'),  # 0x006FA888
    ('?g_player2_input_storage@th105@@3PAEA',
     '?g_replay_storage_lifetime@th105@@3UReplayStorageLifetime@1@A'),  # 0x006FBDD0
    ('?g_network_session@th105@@3PAUNetworkReplayNamesView@1@A',
     '?g_network_session@th105@@3PAUCNetworkBase@1@A'),  # 0x006FBD5C
    ('?build_replay_filename_42a560@ReplayInputStorageView@th105@@QAEXPADPBD1@Z',
     '?build_filename_42a560@ReplayFilenameView@th105@@QAEHPADPBD1@Z'),  # 0x0042A560; return unused
    ('?save_replay_428d90@ReplayInputStorageView@th105@@QAEXPBD@Z',
     '?save_replay_428d90@ReplayInputStorageSaveView@th105@@QAEXPBD@Z'),  # 0x00428D90
    ('?serialize_fixed_slot_envelope@ReplayFixedSlotEnvelope@th105@@QAEXPAUReplayFileWriterView@2@@Z',
     '?serialize_fixed_slot_envelope@FixedSlotEnvelope@th105@@QAEXPAUFileWriter@2@@Z'),  # 0x00428B80
    ('?select_slot_4284c0@ReplayFilenameSlots@th105@@QAEPAUReplayFilenameSlot@2@H@Z',
     '?select_slot_4275e0@FixedSlotStoreView@th105@@QAEPAUFixedBattleSetupSlotView@2@H@Z'),  # 0x004284C0
    ('?g_shared_event_state@th105@@3USharedEventState@1@A',
     '?g_global_battle_setup_state@th105@@3UGlobalBattlePairState@1@A'),  # 0x006FBCC0
    ('_dispatch_indexed_event', '?dispatch_indexed_event@th105@@YAXI@Z'),  # 0x0043B1A0
    ('??0TitleDesignResource@th105@@QAE@XZ', '??0CDesignBase@@QAE@XZ'),  # 0x004217F0
    ('??1TitleDesignResource@th105@@QAE@XZ', '??1CDesignBase@@UAE@XZ'),  # 0x00421890
    ('?bind_object@TitleDesignResource@th105@@QAEXPAPAUUiDesignObject@2@H@Z',
     '?find_object@CDesignBase@@QAEXPAPAUUiDesignObject@th105@@H@Z'),  # 0x0040CC50
    ('?bind_object_alt@TitleDesignResource@th105@@QAEXPAPAUUiDesignObject@2@H@Z',
     '?bind_object_alt@CDesignBase@@QAEXPAPAUUiDesignObject@th105@@H@Z'),  # 0x00420B90
    ('?is_menu_initial_press@th105@@YA_NHHHH@Z',
     '?is_menu_initial_press@th105@@YA_NE_N00@Z'),  # 0x0043ABD0; one stack dword per argument
    ('_is_menu_initial_press', '?is_menu_initial_press@th105@@YA_NE_N00@Z'),  # 0x0043ABD0
    # The Character and AttackObject vtables reuse these unadjusted entries.
    # The void virtual declarations discard the providers' incidental EAX.
    ('?select_sequence@AttackObject@@UAEXH@Z',
     '?select_sequence@AnimationSequenceObjectView@th105@@UAEHH@Z'),  # 0x0045C390
    ('?reset_sequence@AttackObject@@UAEXXZ',
     '?reset_sequence@AnimationSequenceObjectView@th105@@UAEHXZ'),  # 0x0045C460
    ('?next_sequence_block@AttackObject@@UAEEXZ',
     '?next_sequence_block@AnimationSequenceObjectView@th105@@UAEEXZ'),  # 0x0045C220
    ('?previous_sequence_block@AttackObject@@UAEXXZ',
     '?previous_sequence_block@AnimationSequenceObjectView@th105@@UAEHXZ'),  # 0x0045C2B0
    ('?set_sequence_frame@AttackObject@@UAEXF@Z',
     '?set_sequence_frame@AnimationSequenceObjectView@th105@@UAEHF@Z'),  # 0x0045C180
    ('?next_sequence_frame@AttackObject@@UAEEXZ',
     '?next_sequence_frame@AnimationSequenceObjectView@th105@@UAEEXZ'),  # 0x0045C1A0
    ('?previous_sequence_frame@AttackObject@@UAEXXZ',
     '?previous_sequence_frame@AnimationSequenceObjectView@th105@@UAEHXZ'),  # 0x0045C1F0
    ('?load_wave_handle@OpaqueWaveHandleService@th105@@QAEPAIPAIPBD@Z',
     '?load_wave@WaveServiceLifetime@th105@@QAE?AUWaveLoadResult@2@PBD@Z'),  # 0x00401AF0
    ('?prepare_render_transform@Character@th105@@UAEXXZ',
     '?render@FighterRenderView@th105@@QAEXXZ'),  # 0x0045E6E0
    ('?initialize_battle_state@Character@th105@@UAEXXZ',
     '?initialize_fighter_battle_state@Fighter@th105@@QAEXXZ'),  # 0x00460200
    ('?update_movement_action_state@Character@th105@@UAEXXZ',
     '?update_movement_action_state@FighterMovementActionStateView@th105@@QAEXXZ'),  # 0x0045AF60
    ('?update_shared_state@CharacterEx@th105@@UAEXXZ',
     '?update_shared_state_40@FighterSharedUpdate40View@th105@@QAEXXZ'),  # 0x00476D10
    ('?initialize_battle_state@CharacterEx@th105@@UAEXXZ',
     '?reset_sparse_4776d0@FighterSparseResetView@th105@@QAEHXZ'),  # 0x004776D0
    ('?reset_base_460200@FighterSparseResetView@th105@@QAEXXZ',
     '?initialize_fighter_battle_state@Fighter@th105@@QAEXXZ'),  # 0x00460200
    ('?handle_system_command@CharacterEx@th105@@UAEEH@Z',
     '?handle_system_command_4773a0@FighterSystemCommandView@th105@@QAEEH@Z'),  # 0x004773A0
    ('?build_command_flags@CharacterEx@th105@@UAEEXZ',
     '?build_command_flags_476b10@FighterCommandFlagsView@th105@@QAEEXZ'),  # 0x00476B10
    ('?finalize_sequence_entry_45bb10@FighterSharedUpdate40View@th105@@QAEXH@Z',
     '?finalize_sequence_entry_45bb10@Fighter@th105@@QAEXH@Z'),  # 0x0045D110
    ('?publish_texture_state@FighterSharedUpdate40View@th105@@QAEXCF@Z',
     '?publish_texture_state@FighterTextureStateView@th105@@QAEXCF@Z'),  # 0x0045F560
    ('?is_state_13c_in_32_95@th105@@YI_NPAUFighterSharedUpdate40View@1@@Z',
     '?is_state_13c_in_32_95@th105@@YI_NPAUFighter@1@@Z'),  # 0x0045E0E0
    ('?emit_fighter_effect_433cc0@FighterSharedUpdate40View@th105@@QAEXHMMHH@Z',
     '?emit_fighter_effect_433cc0@Fighter@th105@@QAEXHMMHH@Z'),  # 0x00435240
    ('?stage_surface_height_at_x@th105@@YIMPAUFighterSharedUpdate40View@1@@Z',
     '?stage_surface_height_at_x@th105@@YIMPAUFighter@1@@Z'),  # 0x00435D60
    ('?spawn_owned_object_via_manager@FighterSharedUpdate40View@th105@@QAEHHMMHEHH@Z',
     '?spawn_owned_object_via_manager@FighterOwnedObjectSpawnView@th105@@QAEHHMMHHHH@Z'),  # 0x00465190
    ('?set_target_20_enabled_2c@SharedEventStateSystemView@th105@@QAEEEM@Z',
     '?set_target_20_enabled_2c@SharedEventState@th105@@QAEDDM@Z'),  # 0x00427290
    ('?set_target_28_enabled_2e@SharedEventStateSystemView@th105@@QAEEEM@Z',
     '?set_target_28_enabled_2e@SharedEventState@th105@@QAEDDM@Z'),  # 0x004272D0
    ('?set_shared_second_target_476ad0@FighterSystemCommandView@th105@@QAEEEM@Z',
     '?set_shared_second_target@SharedEventStateForwarder@th105@@QAEDDM@Z'),  # 0x00476AD0
    ('?trigger_global_effect@FighterEvent130SystemView@th105@@QAEXH@Z',
     '?trigger_global_effect@EventSubobject130@th105@@QAEXH@Z'),  # 0x00434E90
    ('?set_global_pair@FighterEvent130SystemView@th105@@QAEXMM@Z',
     '?set_global_pair@EventSubobject130@th105@@QAEPAXMM@Z'),  # 0x00434E10
    ('?set_stage_music@FighterEvent130SystemView@th105@@QAEXHH@Z',
     '?set_stage_music_433860@BattleAudioSetupView@th105@@QAEXHH@Z'),  # 0x00434DE0
    ('?g_shared_event_state_system@th105@@3USharedEventStateSystemView@1@A',
     '?g_global_battle_setup_state@th105@@3UGlobalBattlePairState@1@A'),  # 0x006FBCC0
    ('?g_stage_music_mode@th105@@3EA', '?g_battle_transition_mode@th105@@3EA'),  # 0x006FA88F
    ('?set_action@AnimationObject@@UAEXF@Z',
     '?set_action@AnimationSequenceObjectView@th105@@QAEXF@Z'),  # 0x00435200
    ('?set_action_sequence@AnimationObject@@UAEXFH@Z',
     '?set_action_sequence@AnimationSequenceObjectView@th105@@QAEXFH@Z'),  # 0x00435220
    ('?apply_current_frame@AnimationObject@@QAEXXZ',
     '?apply_current_frame@AnimationSpriteFrameView@th105@@QAEXXZ'),  # 0x00436760
    ('?apply_current_frame@AnimationSequenceObjectView@th105@@QAEHXZ',
     '?apply_current_frame@AnimationSpriteFrameView@th105@@QAEXXZ'),  # 0x00436760
    ('?prepare_render_transform@CSelectObject@@UAEXXZ',
     '?prepare_select_transform@AnimationSpriteFrameView@th105@@QAEXXZ'),  # 0x0041FAD0
    ('?update_slot_28@InfoEffectObject@@UAEXXZ', '?update_65cb40@InfoEffectUpdateView@th105@@QAEXXZ'),
    ('?prepare_render_transform@InfoEffectObject@@UAEXXZ', '?transform@InfoEffectVisualView@th105@@QAEXXZ'),
    ('?initialize_effect_action@InfoEffectObject@@UAEXXZ', '?initialize_action@InfoEffectVisualView@th105@@QAEXXZ'),
    ('?update_slot_28@WeatherEffectObject@@UAEXXZ', '?update_663b70@WeatherEffectUpdateView@th105@@QAEXXZ'),
    ('?initialize_effect_action@WeatherEffectObject@@UAEXXZ',
     '?initialize_action_664e10@WeatherEffectEntryView@th105@@QAEXXZ'),
    ('?update_slot_28@EffectObject@@UAEXXZ', '?update_659aa0@EffectObjectUpdateView@th105@@QAEXXZ'),
    ('?initialize_effect_action@EffectObject@@UAEXXZ', '?initialize_action_65bf90@EffectObjectEntryView@th105@@QAEXXZ'),
    ('?prepare_render_transform@InfoEffectVisualView@th105@@QAEXXZ',
     '?prepare_render_transform@AnimationObject@@UAEXXZ'),  # 0x00435360
    ('?advance_frame_and_dispatch@WeatherEffectUpdateView@th105@@QAEEXZ',
     '?advance_frame_and_dispatch@CharacterObjectRuntime@th105@@QAEEXZ'),  # 0x004351C0
    ('?advance_frame_and_dispatch@EffectObjectUpdateView@th105@@QAEEXZ',
     '?advance_frame_and_dispatch@CharacterObjectRuntime@th105@@QAEEXZ'),  # 0x004351C0
    ('?advance_frame_and_dispatch@InfoEffectUpdateView@th105@@QAEEXZ',
     '?advance_frame_and_dispatch@CharacterObjectRuntime@th105@@QAEEXZ'),  # 0x004351C0
    ('?set_components@WeatherMotionView@th105@@QAEXMM@Z',
     '?set_oriented_components_f0_f4@CharacterObjectRuntime@th105@@QAEXMM@Z'),  # 0x00435160
    ('?set_components@EffectObjectMotionView@th105@@QAEXMM@Z',
     '?set_oriented_components_f0_f4@CharacterObjectRuntime@th105@@QAEXMM@Z'),  # 0x00435160
    ('?set_sprite_uv_size@WeatherEffectUpdateView@th105@@QAEXMM@Z',
     '?set_sprite_uv_size@AnimationRenderObjectView@th105@@QAEXMM@Z'),  # 0x00435520
    ('?dispatch_indexed_event_member@InfoEffectVisualView@th105@@QAEXI@Z',
     '?dispatch_indexed_event_member@FighterLandingTransitionView@th105@@QAEXI@Z'),  # 0x004359F0
    ('?dispatch_indexed_event_member@InfoEffectUpdateView@th105@@QAEXI@Z',
     '?dispatch_indexed_event_member@FighterLandingTransitionView@th105@@QAEXI@Z'),  # 0x004359F0
    ('?dispatch_indexed_event_member@EffectObjectEntryView@th105@@QAEXI@Z',
     '?dispatch_indexed_event_member@FighterLandingTransitionView@th105@@QAEXI@Z'),  # 0x004359F0
    ('?dispatch_indexed_event_member@EffectObjectUpdateView@th105@@QAEXI@Z',
     '?dispatch_indexed_event_member@FighterLandingTransitionView@th105@@QAEXI@Z'),  # 0x004359F0
    # VC8 returns the texture handle via the same hidden output pointer.
    ('?load_texture@EventTextureLoadView@th105@@QAE?AUDesignTextureHandle@2@PBDPAI1@Z',
     '?load_texture@TitleResourceManager@th105@@QAEPAIPAIPBD00@Z'),  # 0x00404C90
    ('?load@CsvReaderRuntimeInit@th105@@QAE_NPBD@Z',
     '?load@CsvContext@th105@@QAE_NPBD@Z'),  # 0x0040F150
    ('?advance_row@CsvReaderRuntimeInit@th105@@QAE_NXZ',
     '?advance_row@CsvContext@th105@@QAE_NXZ'),  # 0x0040F680
    ('?next_int@CsvReaderRuntimeInit@th105@@QAEHXZ',
     '?next_int@CsvContext@th105@@QAEHXZ'),  # 0x0040F480
    ('?clear_rows@CsvReaderRuntimeInit@th105@@QAEXXZ',
     '?clear_rows@CsvContext@th105@@QAEXXZ'),  # 0x0040FDB0
    ('?load@CsvReader@th105@@QAE_NPBD@Z', '?load@CsvContext@th105@@QAE_NPBD@Z'),  # 0x0040F150
    ('?advance_row@CsvReader@th105@@QAE_NXZ', '?advance_row@CsvContext@th105@@QAE_NXZ'),  # 0x0040F680
    ('?next_int@CsvReader@th105@@QAEHXZ', '?next_int@CsvContext@th105@@QAEHXZ'),  # 0x0040F480
    ('?next_string@CsvReader@th105@@QAEPAXPAX@Z',
     '?next_string@CsvContext@th105@@QAEXAAV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z'),  # 0x0040F580; return unused
    ('?clear_rows@CsvReader@th105@@QAEXXZ', '?clear_rows@CsvContext@th105@@QAEXXZ'),  # 0x0040FDB0
    ('?update_background_pattern_660b30@th105@@YAXH@Z',
     '?update_weather_emission_660b30@th105@@YAXH@Z'),  # 0x00660B30
    ('?dispatch_info_state_6609f0@InfoEffectUpdateView@th105@@QAEXH@Z',
     '?set_scene_state@InfoEffectGlobalCalls@th105@@QAEXH@Z'),  # 0x006609F0
    ('?emit_info_effect_6609c0@InfoEffectUpdateView@th105@@QAEPAVInfoEffectObject@@HMMHH@Z',
     '?emit@InfoEffectGlobalCalls@th105@@QAEPAVInfoEffectObject@@HMMHH@Z'),  # 0x006609C0
    ('?g_effect_scene_state@th105@@3PAUEffectSceneStateView@1@A',
     '?g_scene_renderer@th105@@3PAUCBattleManagerBase@1@A'),  # 0x006FBCA4
    ('?g_info_effect_emitter@th105@@3PAUInfoEffectEmitterView@1@A',
     '?g_info_manager@th105@@3PAUInfoManager@1@A'),  # 0x006FBCA8
    ('?g_info_visual_manager@th105@@3PAUInfoVisualManagerView@1@A',
     '?g_info_manager@th105@@3PAUInfoManager@1@A'),  # 0x006FBCA8
    ('?g_battle_background_layout@th105@@3UBattleBackgroundLayoutView@1@A',
     '?g_global_battle_setup_state@th105@@3UGlobalBattlePairState@1@A'),  # 0x006FBCC0
    ('?g_battle_background_layout@th105@@3UBattleBackgroundLayoutRenderView@1@A',
     '?g_global_battle_setup_state@th105@@3UGlobalBattlePairState@1@A'),  # 0x006FBCC0
    ('?g_effect_sink@th105@@3PAUEffectSink@1@A',
     '?g_battle_effect_pool@th105@@3PAV?$CEffectManager@VEffectObject@@@@A'),  # 0x006FBCB0
    ('?emit_fighter_effect_433cc0@EffectObjectEntryView@th105@@QAEXHMMHH@Z',
     '?emit_fighter_effect_433cc0@Fighter@th105@@QAEXHMMHH@Z'),  # 0x00435240
    ('?emit_fighter_effect_433cc0@EffectObjectUpdateView@th105@@QAEXHMMHH@Z',
     '?emit_fighter_effect_433cc0@Fighter@th105@@QAEXHMMHH@Z'),  # 0x00435240
    ('?g_battle_object_manager_render@th105@@3PAUBattleObjectManagerRenderView@1@A',
     '?g_battle_object_manager@th105@@3PAUBattleObjectManager@1@A'),  # 0x006FBCA0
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
    # Both initializers pass compiled D3DX effects (not x86 code) to
    # D3DXCreateEffect: the shared sprite service and the battle stage owner.
    target = comparator()
    target.verify_target()
    declarations = []
    for name, address, size in (
        ('battle_effect_program', 0x006C69C0, 0xAC8),
        ('battle_object_effect_blob_6c2db8', 0x006C2DB8, 0x4D0),
    ):
        effect = target.target_bytes(address, size)
        if len(effect) != size or effect[:4] != b'\x01\x09\xff\xfe':
            raise ValueError(f'invalid native D3DX effect payload: {name}')
        initializer = ',\n'.join(', '.join(f'0x{b:02x}' for b in effect[i:i + 16])
                                 for i in range(0, len(effect), 16))
        declarations.append(f'extern const unsigned char {name}[{size:#x}] = {{\n{initializer}\n}};\n')
    path.write_text('namespace th105 {\n' + ''.join(declarations) + '}\n', encoding='ascii')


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
        '/DTH105_SPELL_CARD_CSV_LOAD_ELSEWHERE',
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
