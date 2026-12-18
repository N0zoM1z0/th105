#!/usr/bin/env python3
"""Build and link the native TH105 game with VC8 SP1."""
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
import upstream_boost
import upstream_boost_sources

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
ui/scene/RenderSceneConsumers.cpp
ui/profile/ProfileImeWindow.cpp
ui/profile/ProfileMenuControllerState.cpp
ui/profile/PlayerSlotStorage.cpp
ui/profile/ProfileMenuBaseDataLifetime.cpp
ui/profile/DefaultPlayerProfiles.cpp
ui/profile/ProfileEditorConstructor.cpp
ui/profile/ProfileEditorLeaves.cpp
ui/profile/ProfileEditorRender.cpp
ui/profile/ProfileEditorRuntime.cpp
ui/profile/ProfileEditorSelection.cpp
ui/profile/ProfileMenu.cpp
ui/profile/ProfileMenuCommit.cpp
ui/profile/PlayerSlotRecordReload.cpp
ui/profile/ProfileMenuPrimary.cpp
ui/profile/ProfileMenuCreate.cpp
ui/profile/ProfileMenuOpenEditors.cpp
ui/profile/ProfileMenuCopyDelete.cpp
ui/profile/ProfileMenuRename.cpp
ui/profile/ProfileMenuUpdate.cpp
ui/profile/ProfileMenuCleanup.cpp
ui/profile/ProfileMenuData.cpp
ui/profile/PlayerSlotProfileLoad.cpp
ui/profile/PlayerSlotColor.cpp
ui/profile/GameConfigProfileStartup.cpp
ui/design/TextTextureRuntime.cpp
ui/profile/PlayerSlotDeckView.cpp
ui/profile/PlayerSlotDeckSelection.cpp
ui/scene/AsyncSceneLoad.cpp
ui/scene/SharedSceneBootstrap.cpp
ui/scene/SceneManagerStorage.cpp
ui/scene/SceneManagerBootstrap.cpp
ui/scene/SharedSceneTeardown.cpp
ui/scene/SceneTransitionState.cpp
ui/scene/SceneFadeOverlay.cpp
ui/scene/Logo.cpp
ui/scene/LoadingScene.cpp
ui/scene/LoadingWatchRenderRuntime.cpp
battle/LoadingWatch.cpp
battle/input/BattleInputSlotConfig.cpp
battle/BattleSetupSlots.cpp
battle/BattleSceneLifetime.cpp
battle/BattleSceneDerivedCtors.cpp
battle/BattleSceneNetwork.cpp
battle/BattleNetworkUpdate.cpp
ui/scene/SceneConstructorWave.cpp
ui/scene/SceneLifetimeWave.cpp
ui/scene/EndingUpdateRuntime.cpp
battle/scenario/StoryEndingRuntime.cpp
battle/scenario/StoryPageLoad.cpp
battle/scenario/ScenarioAdvance.cpp
battle/scenario/ScenarioRuntime.cpp
battle/scenario/ScenarioResultRuntime.cpp
battle/scenario/ScenarioResultConstructor.cpp
battle/scenario/ScenarioResultUpdate.cpp
battle/scenario/ScenarioTextEntryLifetime.cpp
battle/scenario/ScenarioTextEntryRelease.cpp
battle/scenario/ScenarioRenderEntryFade.cpp
ui/scene/SceneRenderClusterConstructor.cpp
ui/scene/SceneRenderClusterLifetime.cpp
ui/scene/SceneRenderClusterCleanup.cpp
ui/scene/SceneRenderClusterRuntime.cpp
ui/scene/SceneInterpolationEasing.cpp
ui/scene/SceneInterpolationRuntime.cpp
ui/scene/SceneTimelineLoader.cpp
ui/scene/RenderTimelineList.cpp
ui/scene/RenderTimelineEntry.cpp
ui/scene/RenderTimelineEntryLifetime.cpp
ui/scene/RenderTimelineEntryDestructor.cpp
battle/GameMode.cpp
battle/BattleEffectBootstrap.cpp
battle/BattleBaseEffectLifetime.cpp
battle/effects/EffectResourceLoading.cpp
battle/effects/EffectResourceGroupLifetime.cpp
battle/effects/EffectManagerLifetime.cpp
battle/effects/EffectManagerSpawn.cpp
battle/effects/EffectManagerVirtuals.cpp
battle/effects/EffectObjectManagerBase.cpp
battle/effects/InfoEffectObjectManagerBase.cpp
battle/effects/EffectObjectManagerTrackedList.cpp
battle/effects/EffectObjectManagerRelease.cpp
battle/effects/EffectHandlePoolAcquire.cpp
battle/effects/WeatherEffectPoolAcquire.cpp
battle/effects/EffectAnimationSequenceVirtuals.cpp
battle/effects/InfoEffectManager.cpp
battle/effects/InfoEffectVisual.cpp
battle/effects/InfoEffectUpdate.cpp
battle/effects/WeatherEffectActionEntry.cpp
battle/effects/WeatherEffectUpdate.cpp
battle/effects/EffectObjectActionEntry.cpp
battle/effects/EffectObjectUpdate.cpp
battle/collision/CollisionList.cpp
battle/effects/SystemEffectTrackedRelease.cpp
battle/BattleSetupStateStorage.cpp
battle/BattleSetupStateHelpers.cpp
battle/SharedBattlePhase.cpp
battle/fighter/ActionStateLeafSetters.cpp
battle/effects/SystemEffectManagerSpawn.cpp
battle/effects/SystemEffectTrackedAcquire.cpp
battle/effects/SystemEffectTrackedUpdate.cpp
battle/effects/SystemEffectPoolAcquire.cpp
battle/effects/SystemEffectObject.cpp
battle/BattleSetup.cpp
battle/input/BattleInputConsume.cpp
battle/input/BattleInputControlQueue.cpp
battle/input/BattleInputQueue.cpp
battle/input/BattleInputReady.cpp
battle/input/BattleInputState.cpp
battle/BattleControlCollect.cpp
battle/BattlePhaseBlockRuntime.cpp
battle/BattlePhaseBlockLifetime.cpp
battle/scenario/StoryLoadRuntime.cpp
battle/scenario/StoryScriptRuntime.cpp
battle/scenario/ScenarioEventParser.cpp
battle/scenario/ScenarioDataLifetime.cpp
battle/scenario/ScenarioCommandUpdate.cpp
battle/scenario/ScenarioRender.cpp
battle/scenario/ScenarioResultLifetime.cpp
battle/scenario/ScenarioCharacterInstall.cpp
battle/scenario/ScenarioListFadeUpdate.cpp
battle/scenario/ScenarioLabelSelection.cpp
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
battle/BattleWinQuote.cpp
battle/BattlePhaseWrappers.cpp
battle/BattlePresentationPhase.cpp
battle/fighter/FighterPhases.cpp
battle/fighter/FighterResets.cpp
battle/fighter/FighterPosition.cpp
battle/fighter/FighterFacing.cpp
battle/fighter/FighterState.cpp
battle/fighter/FighterCommonUpdate.cpp
battle/fighter/FighterCommonUpdateHelpers.cpp
battle/fighter/FighterContinuity.cpp
battle/fighter/FighterCpuInputRuntime.cpp
battle/fighter/FighterInputRuntime.cpp
battle/fighter/FighterRoundTransition.cpp
battle/fighter/FighterScriptedInputRuntime.cpp
battle/fighter/CharacterStageBgmLookup.cpp
battle/PairEmbeddedMode.cpp
battle/effects/EventEffectRecordLookup.cpp
battle/effects/BattleEnvironment.cpp
battle/fighter/PostSequenceTransition.cpp
battle/spell/SpellRuntime.cpp
battle/spell/SpellDataRuntime.cpp
battle/spell/SpellDataShuffle.cpp
battle/spell/SpellDataInputSetup.cpp
battle/spell/SpellDisplayCallback.cpp
battle/fighter/FighterSequenceFinalize.cpp
battle/fighter/FighterSequenceEffect.cpp
config/ScoreObservations.cpp
config/ScoreSequenceResult.cpp
battle/scenario/ScenarioStringDispatch.cpp
battle/scenario/ScenarioTransitionConsume.cpp
battle/collision/HitEffects.cpp
battle/collision/HitCounters.cpp
battle/collision/BodyCollision.cpp
battle/collision/Collision.cpp
battle/collision/CollisionPhase.cpp
battle/collision/CollisionPreparation.cpp
battle/collision/ObjectClashes.cpp
battle/collision/ObjectAttacks.cpp
battle/collision/CandidateFighterResolver.cpp
battle/collision/FloatCollisionExtents.cpp
battle/collision/ForwardedHitQuantity.cpp
battle/collision/ObjectResponses.cpp
battle/collision/GeneralHitResolver.cpp
battle/collision/OutcomePaths.cpp
battle/collision/GroupAPairCollision.cpp
battle/collision/GroupBPairCollision.cpp
battle/collision/GeometryGroups.cpp
battle/collision/HitGeometry.cpp
battle/collision/HitQuantities.cpp
battle/collision/HitScalars.cpp
battle/collision/HitScratch.cpp
battle/collision/HitScratchEntry.cpp
battle/collision/OutcomeSelector.cpp
battle/collision/TerminalOutcomes.cpp
battle/collision/CandidateOutcomes.cpp
battle/collision/HitDetection.cpp
input/LocalPracticeBattleControls.cpp
input/PracticeBattlePolicy.cpp
characters/FighterStateHelpers.cpp
characters/AnimationSequenceDispatch.cpp
battle/fighter/FighterPhaseContextLifetime.cpp
battle/fighter/FighterPhaseInitialization.cpp
battle/fighter/FighterPhaseSlotBegin.cpp
battle/fighter/FighterPhaseContextRuntime.cpp
battle/fighter/FighterPhaseRenderState.cpp
battle/fighter/FighterEmbeddedStateRuntime.cpp
battle/BattleRenderHelpers.cpp
battle/BattleBackgroundLayout.cpp
battle/BattleObjectManagerRuntime.cpp
battle/BattleObjectRenderTail.cpp
battle/BattleObjectDispatch.cpp
battle/BattleObjectStage.cpp
battle/background/BackgroundBaseLifetime.cpp
battle/background/BackgroundDerivedRuntime.cpp
battle/background/BackgroundInitializeCommon.cpp
battle/background/BackgroundTransitionRuntime.cpp
battle/background/BackgroundRuntime.cpp
battle/background/BG02Constructor.cpp
battle/background/BG02RenderBack.cpp
battle/background/BG04Constructor.cpp
battle/background/BG04RenderFront.cpp
battle/background/BG16Constructor.cpp
battle/background/BG16RenderFront.cpp
battle/background/BG16RenderMiddle.cpp
battle/effects/EventEffectState.cpp
battle/effects/EventEffectStateLifetime.cpp
battle/effects/EventEffectStateRuntime.cpp
battle/effects/EventEffectRuntimeInitialize.cpp
battle/effects/EventEffectBackgroundRuntime.cpp
battle/effects/WeatherEmission.cpp
battle/effects/EffectGlobalForwarders.cpp
battle/effects/InfoEffectEmitter.cpp
battle/info/InfoManagerBaseLifetime.cpp
battle/info/InfoManagerNormalLifetime.cpp
battle/info/InfoManagerStoryLifetime.cpp
battle/info/InfoManagerResources.cpp
battle/info/InfoManagerStoryResources.cpp
battle/info/InfoManagerBaseBinding.cpp
battle/info/InfoManagerStoryBinding.cpp
battle/info/InfoManagerRuntime.cpp
battle/info/InfoManagerNormalRender.cpp
battle/info/InfoComboResourceLoad.cpp
battle/info/InfoComboResourceRelease.cpp
battle/info/InfoComboRuntime.cpp
battle/info/InfoShortRecordBinding.cpp
battle/info/InfoShortRecordRuntime.cpp
battle/info/InfoLongRecordBinding.cpp
battle/info/InfoLongRecordRuntime.cpp
battle/info/BattleInfoRecord.cpp
battle/info/PlayerInfoPanelLifetime.cpp
battle/info/BattleInfoRecordEffectRuntime.cpp
battle/info/BattleInfoGaugeRuntime.cpp
battle/info/BattleInfoRecordRender.cpp
battle/info/BattleInfoRecordUpdate.cpp
battle/scenario/StoryInfoRecordUpdate.cpp
battle/fighter/SequenceAccess.cpp
battle/fighter/FighterLandingTransition.cpp
battle/fighter/FighterGates.cpp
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
battle/animation/AttackObject.cpp
battle/fighter/FighterCutinLifetime.cpp
battle/fighter/FighterInitialization.cpp
battle/fighter/FighterInputSnapshotResetRuntime.cpp
battle/fighter/FighterRender.cpp
battle/fighter/FighterSharedUpdate.cpp
battle/fighter/FighterTextureState.cpp
battle/SharedEventStateForwarder.cpp
characters/CharacterObjectRuntime.cpp
battle/fighter/FighterPatResourceLoading.cpp
battle/fighter/FighterResourceInitialization.cpp
battle/spell/SpellDataLoadSelector.cpp
battle/spell/SpellCsvWrappers.cpp
battle/spell/SpellCsvFilteredParser.cpp
battle/spell/SpellDataFinalize.cpp
battle/animation/PatRecordLifetime.cpp
assets/PatFileReaderOwner.cpp
battle/collision/OutcomeRandom.cpp
ui/menu/ScenarioMatchPreparation.cpp
ui/menu/MatchRuntimeByMode.cpp
ui/menu/MatchModePreparation.cpp
network/NetworkResultBinding.cpp
network/NetworkResultFinalize.cpp
network/NetworkSessionClear.cpp
network/NetworkSession.cpp
network/transport/NetworkWinsockStorage.cpp
network/transport/NetworkWinsockRuntime.cpp
network/transport/NetworkWinsockConnectionStart.cpp
network/NetworkDerivedConstructor.cpp
network/NetworkDerivedLifetime.cpp
network/NetworkOwnerCallbacks.cpp
network/NetworkBaseConstructorRuntime.cpp
network/NetworkBaseRuntime.cpp
network/NetworkInputConstructor.cpp
network/NetworkEventDefaults.cpp
network/transport/NetworkSendStateCheck.cpp
network/transport/NetworkWinsockConstructorRuntime.cpp
network/transport/NetworkWinsockProbeThread.cpp
network/transport/NetworkWinsockReceiveLinked.cpp
network/transport/NetworkWinsockConnectionWorker.cpp
network/NetworkServerSecondaryDispatchRuntime.cpp
network/NetworkClientSecondaryDispatchRuntime.cpp
network/NetworkClientSecondaryRuntime.cpp
network/NetworkSecondaryRouteRuntime.cpp
network/NetworkServerContinuationRuntime.cpp
network/NetworkServerStateRuntime.cpp
network/packets/NetworkAckInfoSendersRuntime.cpp
network/packets/NetworkAckInfoPacketRuntime.cpp
network/NetworkRequestInfoRuntime.cpp
network/NetworkPrimaryPacketContinuationRuntime.cpp
network/NetworkPrimaryStateRuntime.cpp
network/NetworkPrimaryByteAccessors.cpp
network/NetworkServerPrimaryProtocol.cpp
network/NetworkClientPrimaryProtocol.cpp
network/NetworkClientReplayRuntime.cpp
network/NetworkClientPacing.cpp
network/NetworkClientSnapshotImport.cpp
network/NetworkReplayRequestDispatch.cpp
network/NetworkReplayConsumer.cpp
network/transport/NetworkReceiveLock.cpp
network/packets/NetworkProtocolSerializers.cpp
network/transport/NetworkWinsockShutdown.cpp
network/transport/NetworkWinsockPeerRemoval.cpp
network/packets/NetworkPacketLeafRuntime.cpp
network/NetworkSmallAccessors.cpp
network/transport/NetworkWinsockSendClient.cpp
battle/input/BattleInputFlush.cpp
battle/fighter/CharacterPolicyMaps.cpp
battle/scenario/ScenarioEventNameResolver.cpp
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
ui/profile/ProfileDeckResourceLifetime.cpp
ui/profile/ProfileDeckCommonSpellResources.cpp
ui/profile/ProfileDeckAvailability.cpp
ui/profile/ProfileDeckConstructor.cpp
ui/profile/ProfileDeckCounts.cpp
ui/profile/ProfileDeckDisplay.cpp
ui/profile/ProfileDeckFilter.cpp
ui/profile/ProfileDeckLifetime.cpp
ui/profile/ProfileDeckRender.cpp
ui/profile/ProfileDeckUpdate.cpp
ui/menu/Menu.cpp
ui/select/UiSelectionState.cpp
ui/select/UiSelectionMenuStack.cpp
ui/scene/UiSceneStateFacades.cpp
ui/profile/ProfileUiTrim.cpp
ui/profile/ProfileUiPop.cpp
ui/profile/ProfileUiSelectionUpdate.cpp
ui/profile/ProfileUiStorage.cpp
ui/profile/ProfileUiInit.cpp
ui/profile/ProfileUiLifecycle.cpp
ui/profile/ProfileUiMenuPresentation.cpp
ui/profile/ProfileMenuShared.cpp
ui/profile/ProfileMenuMessage.cpp
ui/profile/ProfileMessageUpdate.cpp
ui/replay/FileList.cpp
ui/replay/FileListFinalize.cpp
ui/profile/ProfileList.cpp
ui/profile/CreateDefaultProfileForList.cpp
library/UnsignedIntDeque.cpp
input/GlobalInputStateFacade.cpp
input/InputActiveSourceFacade.cpp
battle/spell/CommonSpellStorage.cpp
battle/spell/SpellCardCsvLoad.cpp
battle/spell/SpellCardParser.cpp
battle/spell/SpellDataClear.cpp
battle/spell/SpellRecordLookup.cpp
assets/ReplayCodec.cpp
config/ScoreMusicLookup.cpp
config/DefaultDeckLoader.cpp
ui/profile/ProfileDefaults.cpp
assets/CsvReaderRuntime.cpp
assets/CsvReaderAdvanceRow.cpp
ui/replay/ReplayHeaderVersion.cpp
ui/replay/ReplayHeaderRead.cpp
ui/replay/ReplayList.cpp
ui/replay/ReplayMenuBrowse.cpp
ui/replay/ReplayMenuDelete.cpp
ui/replay/ReplayMenuLifetime.cpp
ui/replay/ReplayMenuMode.cpp
ui/replay/ReplayMenuRefresh.cpp
ui/replay/ReplayMenuRender.cpp
ui/replay/ReplayMenuUpdate.cpp
ui/replay/FileListParent.cpp
ui/replay/FileListCurrentDirectory.cpp
ui/menu/MenuResult.cpp
ui/menu/MenuResultRefresh.cpp
ui/menu/MenuResultUpdate.cpp
ui/menu/ResultList.cpp
ui/menu/ResultListPopulate.cpp
battle/scenario/ScriptCommandRegistry.cpp
battle/scenario/ScriptCommandRuntime.cpp
battle/scenario/ScriptCommandLifetime.cpp
battle/scenario/ScriptFileLoading.cpp
battle/scenario/ScriptNextCommand.cpp
battle/animation/EffectSpriteTransforms.cpp
battle/animation/EffectSpriteScaleXYZ.cpp
battle/animation/AnimationSpriteFrame.cpp
battle/animation/AnimationSpriteUv.cpp
battle/animation/AnimationRenderMain.cpp
battle/animation/AnimationRenderTransforms.cpp
battle/animation/AnimationRenderColor.cpp
battle/animation/AnimationAuxiliaryRender.cpp
battle/animation/SpriteRenderEffects.cpp
battle/animation/SpriteRenderLumaAlpha.cpp
ui/select/SelectObjectTransform.cpp
battle/animation/SpriteRenderFinalizer.cpp
battle/animation/SpriteTextureWrapper.cpp
ui/design/CNumberNativeProviders.cpp
ui/design/DesignBaseRender.cpp
ui/design/DesignObjectBinding.cpp
ui/design/DesignObjectLookup.cpp
ui/design/DesignTree.cpp
ui/design/DesignRenderNativeProviders.cpp
ui/profile/ProfileRenderListColorRuntime.cpp
ui/menu/MenuCursor.cpp
ui/menu/MenuCursorBindings.cpp
ui/menu/MenuRenderCursor.cpp
ui/menu/MenuConfigConstructor.cpp
ui/menu/MenuConfigPresentation.cpp
ui/menu/MenuConfigUpdate.cpp
ui/menu/MenuConfigSecondary.cpp
ui/menu/BattleMenuConstructor.cpp
ui/menu/BattleMenuUpdate.cpp
ui/menu/BattleMenuRender.cpp
ui/menu/MenuPracticeConstructor.cpp
ui/menu/MenuPracticeRuntime.cpp
ui/menu/MenuPracticeUpdate.cpp
ui/profile/ProfileKeyConfigRuntime.cpp
ui/profile/ProfileKeyCapture.cpp
ui/profile/ProfileSubmenuLifetime.cpp
ui/profile/ProfileCharacterSelectConstructor.cpp
ui/profile/ProfileCharacterSelectRender.cpp
ui/profile/ProfileCharacterSelectUpdate.cpp
ui/profile/ProfileCharacterSelectPreview.cpp
ui/select/SelectScenarioCtor.cpp
ui/select/SelectScenario.cpp
ui/select/SelectScenarioHooks.cpp
ui/select/SelectScenarioPreview.cpp
ui/select/SelectScenarioFlow.cpp
ui/select/SelectScenarioRender.cpp
ui/select/MenuSelect.cpp
ui/select/MenuSelectPlayer.cpp
ui/select/MenuSelectPrimary.cpp
ui/menu/MenuContinueEndLifetime.cpp
ui/menu/MenuContinueEndRuntime.cpp
ui/menu/MenuEndInitialization.cpp
ui/menu/ContinueReplaySave.cpp
ui/connect/ConnectConfigFile.cpp
ui/connect/ConnectKey.cpp
ui/connect/MenuConnectText.cpp
ui/connect/MenuConnectAddressList.cpp
ui/connect/MenuConnectConstructorRuntime.cpp
ui/connect/MenuConnectDigitEditor.cpp
ui/connect/MenuConnectEndpointActions.cpp
ui/connect/MenuConnectEndpointRuntime.cpp
ui/connect/MenuConnectEndpointSelection.cpp
ui/connect/MenuConnectFinalizeMessage.cpp
ui/connect/MenuConnectHistoryList.cpp
ui/connect/MenuConnectHistoryRuntime.cpp
ui/connect/MenuConnectJoinState.cpp
ui/connect/MenuConnectLifetime.cpp
ui/connect/MenuConnectMainState.cpp
ui/connect/MenuConnectRender.cpp
ui/connect/MenuConnectStateOne.cpp
ui/connect/MenuConnectStateSix.cpp
ui/connect/MenuConnectStateUtilities.cpp
ui/menu/MenuOverlayWave.cpp
config/ScoreDisplayName.cpp
battle/BattleContinueRoundReset.cpp
battle/SharedEventState.cpp
battle/input/BattleInputRecordingSave.cpp
battle/input/BattleInputRecording.cpp
battle/input/FixedSlotEnvelopeDeserialize.cpp
battle/input/FixedSlotEnvelope.cpp
battle/input/FixedSlotEnvelopeSerialize.cpp
battle/input/ReplayFilename.cpp
ui/menu/ConfigClose.cpp
ui/menu/MenuMusicRuntime.cpp
ui/menu/MusicListLifetime.cpp
ui/menu/MusicListPopulate.cpp
ui/design/GuideOverlay.cpp
ui/design/GuideOverlayUpdate.cpp
ui/menu/MenuSceneData.cpp
ui/scene/Title.cpp
ui/scene/TitleConstructorRuntime.cpp
ui/scene/TitleRender.cpp
ui/scene/TitleUpdateRuntime.cpp
ui/select/SelectConstructor.cpp
ui/select/SelectDestructor.cpp
ui/select/SelectSceneEntry.cpp
ui/select/SelectSceneUpdate.cpp
ui/select/SelectUpdateFlow.cpp
ui/select/SelectStageUpdate.cpp
ui/select/SelectCharacterUpdate.cpp
ui/select/SelectCharacterBinding.cpp
ui/select/SelectRender.cpp
ui/select/SelectNetworkRuntime.cpp
ui/scene/SceneDerivedSelectLoadingCtors.cpp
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
ui/menu/ResultInputRecordAccess.cpp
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
battle/animation/AnimationAuxiliarySprite.cpp
battle/animation/AnimationRenderCallback.cpp
battle/animation/AnimationRenderPassFinalizer.cpp
battle/fighter/CommonFighterActionInitialization.cpp
battle/fighter/FighterCommonActionState.cpp
battle/fighter/FighterDirectionalActionGate.cpp
battle/fighter/FighterEventCycle.cpp
battle/fighter/FighterRenderHistoryConfig.cpp
battle/fighter/FighterSequenceRotate.cpp
battle/fighter/FighterSequenceWindow.cpp
battle/collision/OutcomeRandomRange.cpp
characters/alice/AliceObjectEffects.cpp
characters/CharacterObjectEffects.cpp
characters/CharacterObjectSecondaryAnimation.cpp
characters/CharacterObjectSharedPrimitives.cpp
characters/CommandGates.cpp
characters/ObjectAction980.cpp
characters/udonge/UdongeActionVisualState.cpp
characters/youmu/YoumuObjectRecords.cpp
characters/yukari/YukariCommandGates.cpp
engine/AbsoluteScalarFloat.cpp
engine/AngleAtan2.cpp
engine/AngleRatio.cpp
engine/AngleTangent.cpp
engine/SqrtFloat.cpp
engine/StrictFpMathPrimitives.cpp
battle/collision/CollisionDebugGeometry.cpp
battle/fighter/FighterFactory.cpp
battle/fighter/FighterGiantSharedPrimitives.cpp
battle/animation/SecondaryAnimationRender.cpp
characters/alice/AliceActionEntry.cpp
characters/alice/AliceConstructor.cpp
characters/alice/AliceControlMode.cpp
characters/alice/AliceCpuPolicy.cpp
characters/alice/AliceEventBridge.cpp
characters/alice/AliceFighterActionState.cpp
characters/alice/AliceInputPolicy.cpp
characters/alice/AliceObjectActionEntry.cpp
characters/alice/AliceObjectUpdate.cpp
characters/aya/AyaActionInitialization.cpp
characters/aya/AyaActionState.cpp
characters/aya/AyaControlMode.cpp
characters/aya/AyaCpuActionPolicy.cpp
characters/aya/AyaEventBridge.cpp
characters/aya/AyaInputPolicy.cpp
characters/aya/AyaObjectActionEntry.cpp
characters/aya/AyaObjectActionState.cpp
characters/CharacterObject.cpp
characters/CharacterObjectExDestructors.cpp
characters/CharacterObjectManagerCtors.cpp
characters/CharacterObjectManagerRuntime.cpp
characters/CharacterRoundResetRuntime.cpp
characters/CpuActionPolicies.cpp
characters/FighterMotionReset.cpp
characters/iku/IkuActionInitialization.cpp
characters/iku/IkuActionState.cpp
characters/iku/IkuControlMode.cpp
characters/iku/IkuEventBridge.cpp
characters/iku/IkuInputPolicy.cpp
characters/iku/IkuObjectActionEntry.cpp
characters/iku/IkuObjectUpdate.cpp
characters/komachi/KomachiActionInitialization.cpp
characters/komachi/KomachiActionState.cpp
characters/komachi/KomachiControlMode.cpp
characters/komachi/KomachiEventBridge.cpp
characters/komachi/KomachiInputPolicy.cpp
characters/komachi/KomachiObjectActionEntry.cpp
characters/komachi/KomachiObjectUpdate.cpp
characters/marisa/MarisaActionInitialization.cpp
characters/marisa/MarisaActionState.cpp
characters/marisa/MarisaControlMode.cpp
characters/marisa/MarisaCpuPolicy.cpp
characters/marisa/MarisaEventBridge.cpp
characters/marisa/MarisaInputPolicy.cpp
characters/marisa/MarisaObjectActionEntry.cpp
characters/marisa/MarisaObjectUpdate.cpp
characters/patchouli/PatchouliActionInitialization.cpp
characters/patchouli/PatchouliActionState.cpp
characters/patchouli/PatchouliControlMode.cpp
characters/patchouli/PatchouliEventBridge.cpp
characters/patchouli/PatchouliInputPolicy.cpp
characters/patchouli/PatchouliObjectActionEntry.cpp
characters/patchouli/PatchouliObjectUpdate.cpp
characters/reimu/ReimuActionInitialization.cpp
characters/reimu/ReimuActionStateRoot.cpp
characters/reimu/ReimuControlMode.cpp
characters/reimu/ReimuCpuActionPolicy.cpp
characters/reimu/ReimuEventBridge.cpp
characters/reimu/ReimuInputPolicy.cpp
characters/reimu/ReimuObjectActionEntry.cpp
characters/reimu/ReimuObjectActionStateStaging.cpp
characters/remilia/RemiliaActionInitialization.cpp
characters/remilia/RemiliaActionState.cpp
characters/remilia/RemiliaControlMode.cpp
characters/remilia/RemiliaEventBridge.cpp
characters/remilia/RemiliaInputPolicy.cpp
characters/remilia/RemiliaObjectActionEntry.cpp
characters/remilia/RemiliaObjectActionState.cpp
characters/RosterCharacterConstructors.cpp
characters/RosterObjectPools.cpp
characters/RosterObjectRelease.cpp
characters/RosterObjectSpawns.cpp
characters/RosterOwnedObjects.cpp
characters/sakuya/SakuyaActionInitialization.cpp
characters/sakuya/SakuyaActionState.cpp
characters/sakuya/SakuyaControlMode.cpp
characters/sakuya/SakuyaEventBridge.cpp
characters/sakuya/SakuyaInputPolicy.cpp
characters/sakuya/SakuyaObjectActionEntry.cpp
characters/sakuya/SakuyaObjectSpawn.cpp
characters/sakuya/SakuyaObjectUpdate.cpp
characters/sakuya/SakuyaOwnedObjects.cpp
characters/suika/SuikaActionInitialization.cpp
characters/suika/SuikaActionState.cpp
characters/suika/SuikaControlMode.cpp
characters/suika/SuikaEventBridge.cpp
characters/suika/SuikaInputPolicy.cpp
characters/suika/SuikaObjectActionEntry.cpp
characters/suika/SuikaObjectUpdate.cpp
characters/TObjectManagerBase.cpp
characters/tenshi/TenshiActionInitialization.cpp
characters/tenshi/TenshiActionState.cpp
characters/tenshi/TenshiControlMode.cpp
characters/tenshi/TenshiEventBridge.cpp
characters/tenshi/TenshiInputPolicy.cpp
characters/tenshi/TenshiObjectActionEntry.cpp
characters/tenshi/TenshiObjectUpdate.cpp
characters/udonge/UdongeActionEntry.cpp
characters/udonge/UdongeActionState.cpp
characters/udonge/UdongeControlMode.cpp
characters/udonge/UdongeEventBridge.cpp
characters/udonge/UdongeInputPolicy.cpp
characters/udonge/UdongeObjectActionEntry.cpp
characters/udonge/UdongeObjectUpdate.cpp
characters/youmu/YoumuActionState.cpp
characters/youmu/YoumuConstructor.cpp
characters/youmu/YoumuControlMode.cpp
characters/youmu/YoumuEventBridge.cpp
characters/youmu/YoumuHistoryVirtual.cpp
characters/youmu/YoumuFighterActionInitialization.cpp
characters/youmu/YoumuInputPolicy.cpp
characters/youmu/YoumuObjectActionEntry.cpp
characters/youmu/YoumuObjectActionState.cpp
characters/yukari/YukariActionInitialization.cpp
characters/yukari/YukariActionState.cpp
characters/yukari/YukariControlMode.cpp
characters/yukari/YukariEventBridge.cpp
characters/yukari/YukariInputPolicy.cpp
characters/yukari/YukariObjectActionEntry.cpp
characters/yukari/YukariObjectUpdate.cpp
characters/yuyuko/YuyukoActionInitialization.cpp
characters/yuyuko/YuyukoActionState.cpp
characters/yuyuko/YuyukoControlMode.cpp
characters/yuyuko/YuyukoEventBridge.cpp
characters/yuyuko/YuyukoInputPolicy.cpp
characters/yuyuko/YuyukoObjectActionEntry.cpp
characters/yuyuko/YuyukoObjectUpdate.cpp
audio/SoundVolumeService.cpp
battle/BattleEvents.cpp
ui/menu/ConfigAudioHelpers.cpp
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
    ('?prepare_battle_setup@CBattleManagerStory@th105@@UAEXPAUMatchSetup@2@@Z',
     '?initialize_or_transition@BattleController@th105@@QAEXPAUMatchSetup@2@@Z'),  # 0x00470880
    ('?dispatch_battle_state_frame_472b20@CBattleManagerStory@th105@@UAEHXZ',
     '?dispatch_battle_state_frame_470940@BattleController@th105@@QAEHXZ'),  # 0x00471340
    ('?run_full_pipeline@CBattleManagerStory@th105@@UAEHXZ',
     '?run_full_pipeline@CBattleManager@th105@@UAEHXZ'),  # 0x00471630
    ('?constant_one@CBattleManagerStory@th105@@UAEHXZ',
     '?constant_one@CBattleManager@th105@@UAEHXZ'),  # 0x00471920
    ('?mark_terminal_pending_if_state_not_3_472490@CBattleManagerStory@th105@@UAEXPAUFighter@2@@Z',
     '?publish_fighter_terminal_effect@BattleController@th105@@QAEXPAUFighter@2@@Z'),  # 0x00470D00
    ('?post_pipeline_slot_30@CBattleManagerStory@th105@@UAEXXZ',
     '?advance_round_resolution@BattleController@th105@@QAEXXZ'),  # 0x00470D60
    ('?transition_slot_34@CBattleManagerStory@th105@@UAEXH@Z',
     '?dispatch_round_phase_34@BattleController@th105@@UAEXH@Z'),  # 0x00470F00
    ('?pre_reset_slot_40@CBattleManagerStory@th105@@UAEXXZ',
     '?initialize_round_state@BattleController@th105@@QAEXXZ'),  # 0x00470BC0
    ('?prepare_match_roster@CBattleManagerStory@th105@@QAEXXZ',
     '?prepare_match_roster@BattleController@th105@@QAEXXZ'),  # 0x00470A60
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
    ('?resolve_object_clashes@CollisionPhase@th105@@QAEXXZ',
     '?resolve_object_clashes@ClashContext@th105@@QAEXXZ'),  # 0x0046DD40
    ('?resolve_attacks_on_objects@CollisionPhase@th105@@QAEXXZ',
     '?resolve_attacks_on_objects@CollisionContext@th105@@QAEXXZ'),  # 0x0046DB30
    ('?resolve_attack_candidate_against_fighter@CollisionPhase@th105@@QAEXPAXPAUPhaseFighter@2@@Z',
     '?resolve_attack_candidate_against_fighter@CollisionContext@th105@@QAEXPAUAttackCandidate@2@PAUFighter@2@@Z'),  # 0x0046DA10
    ('?resolve_group_b_object_clash@ClashContext@th105@@QAEXPAX0@Z',
     '?resolve_group_b_object_clash@CollisionContext@th105@@QAEXPAUCollisionObject@2@0@Z'),  # 0x0046CA80
    ('?reduce_card_gauge@PhaseFighter@th105@@QAEXF@Z',
     '?reduce_card_gauge@Fighter@th105@@QAEXF@Z'),  # 0x0045D510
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
    ('?update_after_sequence_consume@PostSequenceContextView@th105@@QAEXXZ',
     '?bind_story_values_471d00@CInfoManagerStory@th105@@QAEXXZ'),  # 0x00471D00
    ('?update_global_battle_setup_state_first@th105@@YIXPAX@Z',
     '?update_first@GlobalBattlePairState@th105@@QAEXXZ'),  # 0x00426BB0
    ('?update_global_battle_setup_state_second@th105@@YIXPAX@Z',
     '?update_second@GlobalBattlePairState@th105@@QAEXXZ'),  # 0x00426DF0
    ('?g_global_battle_setup_state@th105@@3PAEA',
     '?g_global_battle_setup_state@th105@@3UGlobalBattlePairState@1@A'),  # 0x006FBCC0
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
    ('?poll_synchronized_input@BattleInputGate@th105@@QAEEXZ',
     '?is_ready@BattleInputReadyView@th105@@QAEEXZ'),  # 0x004712B0
    ('?queue_control_word@BattleInputGate@th105@@QAEXG@Z',
     '?queue_control_word@BattleInputGateQueueView@th105@@QAEXI@Z'),  # 0x0042B270; low word
    ('?push_back@ShortDeque8@th105@@QAEPAFPBF@Z',
     '?push_back@?$deque@FV?$allocator@F@std@@@std@@QAEXABF@Z'),  # 0x0042AA90; return unused
    ('?update_scripted_input_state@Fighter@th105@@QAEXXZ',
     '?update@ScriptedInputView@th105@@QAEXXZ'),  # 0x00463E40
    ('?reset_transition_counters@FighterTransitionView@th105@@QAEXXZ',
     '?reset_fighter_round_counters@th105@@YIXPAUFighter@1@@Z'),  # 0x0045F610
    ('?add_clamped_counts@PhaseTallyView@th105@@QAEXHHH@Z',
     '?add_nonnegative@ScenarioResultResource@th105@@QAEXHHH@Z'),  # 0x004547E0
    ('?consume_transition_code@ScenarioTransitionView@th105@@QAEHXZ',
     '?consume_transition_code@ScenarioTransitionConsumeView@th105@@QAEHXZ'),  # 0x0045A360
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
    ('?build_replay_filename@ReplayInputStorageView@th105@@QAEXPADPBD1@Z',
     '?build_filename@ReplayFilenameView@th105@@QAEHPADPBD1@Z'),  # 0x0042A560; return unused
    ('?save_replay@ReplayInputStorageView@th105@@QAEXPBD@Z',
     '?save_replay@ReplayInputStorageSaveView@th105@@QAEXPBD@Z'),  # 0x00428D90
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
     '?update_shared_state_slot@FighterSharedUpdateView@th105@@QAEXXZ'),  # 0x00476D10
    ('?unknown_menu_method@CMenuResult@th105@@UAEXXZ',
     '?unknown_menu_method@CMenuReplay@th105@@UAEXXZ'),  # 0x00446F60
    ('?on_scene_exit@Ending@th105@@UAEXH@Z',
     '?on_scene_exit@CSelectScenario@th105@@UAEXH@Z'),  # 0x0041FB70
    ('?update_shared_state@Youmu@@UAEXXZ',
     '?update_history@YoumuHistoryView@th105@@QAEXXZ'),  # 0x00539B70
    ('?update_common_history@YoumuHistoryBaseView@th105@@QAEXXZ',
     '?update_shared_state_slot@FighterSharedUpdateView@th105@@QAEXXZ'),  # 0x00476D10
    ('?initialize_battle_state@CharacterEx@th105@@UAEXXZ',
     '?reset_sparse@FighterSparseResetView@th105@@QAEHXZ'),  # 0x004776D0
    ('?reset_base_460200@FighterSparseResetView@th105@@QAEXXZ',
     '?initialize_fighter_battle_state@Fighter@th105@@QAEXXZ'),  # 0x00460200
    ('?handle_system_command@CharacterEx@th105@@UAEEH@Z',
     '?handle_system_command_4773a0@FighterSystemCommandView@th105@@QAEEH@Z'),  # 0x004773A0
    ('?build_command_flags@CharacterEx@th105@@UAEEXZ',
     '?build_command_flags_476b10@FighterCommandFlagsView@th105@@QAEEXZ'),  # 0x00476B10
    ('?finalize_sequence_entry_45bb10@FighterSharedUpdateView@th105@@QAEXH@Z',
     '?finalize_sequence_entry_45bb10@Fighter@th105@@QAEXH@Z'),  # 0x0045D110
    ('?publish_texture_state@FighterSharedUpdateView@th105@@QAEXCF@Z',
     '?publish_texture_state@FighterTextureStateView@th105@@QAEXCF@Z'),  # 0x0045F560
    ('?is_state_13c_in_32_95@th105@@YI_NPAUFighterSharedUpdateView@1@@Z',
     '?is_state_13c_in_32_95@th105@@YI_NPAUFighter@1@@Z'),  # 0x0045E0E0
    ('?emit_fighter_effect_433cc0@FighterSharedUpdateView@th105@@QAEXHMMHH@Z',
     '?emit_fighter_effect_433cc0@Fighter@th105@@QAEXHMMHH@Z'),  # 0x00435240
    ('?stage_surface_height_at_x@th105@@YIMPAUFighterSharedUpdateView@1@@Z',
     '?stage_surface_height_at_x@th105@@YIMPAUFighter@1@@Z'),  # 0x00435D60
    ('?spawn_owned_object_via_manager@FighterSharedUpdateView@th105@@QAEHHMMHEHH@Z',
     '?spawn_owned_object_via_manager@FighterOwnedObjectSpawnView@th105@@QAEHHMMHHHH@Z'),  # 0x00465190
    ('?set_target_20_enabled_2c@SharedEventStateSystemView@th105@@QAEEEM@Z',
     '?set_target_20_enabled_2c@SharedEventState@th105@@QAEDDM@Z'),  # 0x00427290
    ('?set_target_28_enabled_2e@SharedEventStateSystemView@th105@@QAEEEM@Z',
     '?set_target_28_enabled_2e@SharedEventState@th105@@QAEDDM@Z'),  # 0x004272D0
    ('?set_shared_second_target_476ad0@FighterSystemCommandView@th105@@QAEEEM@Z',
     '?set_shared_second_target@SharedEventStateForwarder@th105@@QAEDDM@Z'),  # 0x00476AD0
    ('?announce_weather@FighterEvent130SystemView@th105@@QAEXH@Z',
     '?announce_weather@BattleEnvironment@th105@@QAEXH@Z'),  # 0x00434E90
    ('?set_global_pair@FighterEvent130SystemView@th105@@QAEXMM@Z',
     '?set_global_pair@BattleEnvironment@th105@@QAEPAXMM@Z'),  # 0x00434E10
    ('?set_stage_music@FighterEvent130SystemView@th105@@QAEXHH@Z',
     '?set_stage_music_433860@BattleAudioSetupView@th105@@QAEXHH@Z'),  # 0x00434DE0
    ('?g_shared_event_state_system@th105@@3USharedEventStateSystemView@1@A',
     '?g_global_battle_setup_state@th105@@3UGlobalBattlePairState@1@A'),  # 0x006FBCC0
    ('?release_all_tracked_objects@CharacterObjectManagerBaseRuntime@th105@@QAEXXZ',
     '?release_all_tracked_objects@?$TObjectManagerBase@VReimuObject@@VCharacterObject@@@@QAEXXZ'),  # 0x0056DA90
    ('?release_handle@CharacterObjectPoolRuntime50@th105@@QAEXI@Z',
     '?release_handle@?$CHandleManagerEx@VReimuObject@@@@QAEXI@Z'),  # 0x0056D8F0
    ('?on_character_object_update@CharacterManagerLinkedRuntimeView@th105@@QAEXXZ',
     '?update_secondary@SecondaryAnimationRenderRuntimeView@th105@@QAEXXZ'),  # 0x004309F0
    ('?render_group_callback@CharacterManagerObjectRuntimeView@th105@@QAEXC@Z',
     '?render_group_callback@AnimationRenderObjectView@th105@@QAEXC@Z'),  # 0x00493820
    ('?render_special@CharacterManagerObjectRuntimeView@th105@@QAEHXZ',
     '?render_debug_geometry@CollisionDebugObjectView@th105@@QAEXXZ'),  # 0x0045E950; result unused
    # Shared helper calls reached from the exact fighter and object roots.
    # These groups keep the catalogued REL32 destination and call signature.
    # The no-stack-argument stage query receives the same +0xEC reader in ECX.
    *((view, '?Fighter_zero_velocity_acceleration@FighterMotionResetView@th105@@QAEXXZ') for view in (  # 0x0045AF40
        '?zero_motion@AyaActionEntryView@th105@@QAEXXZ',
        '?zero_motion@AyaActionStateView@th105@@QAEXXZ',
        '?zero_motion@IkuActionEntryView@th105@@QAEXXZ',
        '?zero_motion@KomachiActionEntryView@th105@@QAEXXZ',
        '?zero_motion@KomachiActionStateView@th105@@QAEXXZ',
        '?zero_motion@MarisaActionEntryView@th105@@QAEXXZ',
        '?zero_motion@MarisaActionStateView@th105@@QAEXXZ',
        '?zero_motion@PatchouliActionEntryView@th105@@QAEXXZ',
        '?zero_motion@PatchouliActionStateView@th105@@QAEXXZ',
        '?zero_motion@ReimuFinalizationView@th105@@QAEXXZ',
        '?zero_motion@RemiliaActionEntryView@th105@@QAEXXZ',
        '?zero_motion@RemiliaActionStateView@th105@@QAEXXZ',
        '?zero_motion@SakuyaActionEntryView@th105@@QAEXXZ',
        '?zero_motion@SakuyaActionStateView@th105@@QAEXXZ',
        '?zero_motion@SuikaActionEntryView@th105@@QAEXXZ',
        '?zero_motion@SuikaActionStateView@th105@@QAEXXZ',
        '?zero_motion@TenshiActionEntryView@th105@@QAEXXZ',
        '?zero_motion@TenshiActionStateView@th105@@QAEXXZ',
        '?zero_motion@UdongeActionStateView@th105@@QAEXXZ',
        '?zero_motion@YoumuFighterActionEntryView@th105@@QAEXXZ',
        '?zero_motion@YukariActionEntryView@th105@@QAEXXZ',
        '?zero_motion@YukariActionStateView@th105@@QAEXXZ',
        '?zero_motion@YuyukoActionEntryView@th105@@QAEXXZ',
        '?zero_motion@YuyukoActionStateView@th105@@QAEXXZ',
        '?zero_velocity_acceleration@AliceActionEntryView@th105@@QAEXXZ',
        '?zero_velocity_acceleration@AliceEventView@th105@@QAEXXZ',
        '?zero_velocity_acceleration@AliceFighterActionStateView@th105@@QAEXXZ',
        '?zero_velocity_acceleration@AyaEventView@th105@@QAEXXZ',
        '?zero_velocity_acceleration@IkuActionStateView@th105@@QAEXXZ',
        '?zero_velocity_acceleration@IkuEventView@th105@@QAEXXZ',
        '?zero_velocity_acceleration@KomachiEventView@th105@@QAEXXZ',
        '?zero_velocity_acceleration@MarisaEventView@th105@@QAEXXZ',
        '?zero_velocity_acceleration@PatchouliEventView@th105@@QAEXXZ',
        '?zero_velocity_acceleration@ReimuActionStatePreludeView@th105@@QAEXXZ',
        '?zero_velocity_acceleration@ReimuEventView@th105@@QAEXXZ',
        '?zero_velocity_acceleration@RemiliaEventView@th105@@QAEXXZ',
        '?zero_velocity_acceleration@SakuyaEventView@th105@@QAEXXZ',
        '?zero_velocity_acceleration@SuikaControlModeView@th105@@QAEXXZ',
        '?zero_velocity_acceleration@SuikaEventView@th105@@QAEXXZ',
        '?zero_velocity_acceleration@TenshiEventView@th105@@QAEXXZ',
        '?zero_velocity_acceleration@UdongeActionEntryView@th105@@QAEXXZ',
        '?zero_velocity_acceleration@UdongeEventView@th105@@QAEXXZ',
        '?zero_velocity_acceleration@YoumuActionStateView@th105@@QAEXXZ',
        '?zero_velocity_acceleration@YoumuEventView@th105@@QAEXXZ',
        '?zero_velocity_acceleration@YukariEventView@th105@@QAEXXZ',
        '?zero_velocity_acceleration@YuyukoEventView@th105@@QAEXXZ',
    )),
    *((view, '?dispatch_character_wave_handle@AnimationSequenceObjectView@th105@@QAEXI@Z') for view in (  # 0x0045C030
        '?dispatch_character_wave_handle@AliceFighterActionStateView@th105@@QAEXI@Z',
        '?dispatch_character_wave_handle@AliceObjectEntryView@th105@@QAEXI@Z',
        '?dispatch_character_wave_handle@AliceUpdateOwnerView@th105@@QAEXI@Z',
        '?dispatch_character_wave_handle@AyaActionEntryView@th105@@QAEXI@Z',
        '?dispatch_character_wave_handle@AyaActionStateView@th105@@QAEXI@Z',
        '?dispatch_character_wave_handle@IkuActionStateView@th105@@QAEXI@Z',
        '?dispatch_character_wave_handle@IkuControlModeView@th105@@QAEXI@Z',
        '?dispatch_character_wave_handle@IkuUpdateFighterView@th105@@QAEXI@Z',
        '?dispatch_character_wave_handle@KomachiActionStateView@th105@@QAEXI@Z',
        '?dispatch_character_wave_handle@KomachiUpdateOwnerView@th105@@QAEXI@Z',
        '?dispatch_character_wave_handle@MarisaActionEntryView@th105@@QAEXI@Z',
        '?dispatch_character_wave_handle@MarisaActionStateView@th105@@QAEXI@Z',
        '?dispatch_character_wave_handle@MarisaSpawnOwnerView@th105@@QAEXI@Z',
        '?dispatch_character_wave_handle@PatchouliActionStateView@th105@@QAEXI@Z',
        '?dispatch_character_wave_handle@PatchouliControlModeView@th105@@QAEXI@Z',
        '?dispatch_character_wave_handle@PatchouliUpdateFighterView@th105@@QAEXI@Z',
        '?dispatch_character_wave_handle@ReimuActionStatePreludeView@th105@@QAEXI@Z',
        '?dispatch_character_wave_handle@ReimuObjectOwnerSpawnView@th105@@QAEXI@Z',
        '?dispatch_character_wave_handle@RemiliaActionStateView@th105@@QAEXI@Z',
        '?dispatch_character_wave_handle@RemiliaUpdateOwnerView@th105@@QAEXI@Z',
        '?dispatch_character_wave_handle@SakuyaActionStateView@th105@@QAEXI@Z',
        '?dispatch_character_wave_handle@SakuyaObjectUpdateView@th105@@QAEXI@Z',
        '?dispatch_character_wave_handle@SuikaActionEntryView@th105@@QAEXI@Z',
        '?dispatch_character_wave_handle@SuikaActionStateView@th105@@QAEXI@Z',
        '?dispatch_character_wave_handle@SuikaUpdateOwnerView@th105@@QAEXI@Z',
        '?dispatch_character_wave_handle@TenshiActionStateView@th105@@QAEXI@Z',
        '?dispatch_character_wave_handle@TenshiObjectEntryView@th105@@QAEXI@Z',
        '?dispatch_character_wave_handle@TenshiUpdateFighterView@th105@@QAEXI@Z',
        '?dispatch_character_wave_handle@UdongeActionEntryView@th105@@QAEXI@Z',
        '?dispatch_character_wave_handle@UdongeActionStateView@th105@@QAEXI@Z',
        '?dispatch_character_wave_handle@UdongeControlModeView@th105@@QAEXI@Z',
        '?dispatch_character_wave_handle@UdongeObjectEntryView@th105@@QAEXI@Z',
        '?dispatch_character_wave_handle@UdongeUpdateOwnerView@th105@@QAEXI@Z',
        '?dispatch_character_wave_handle@YoumuActionStateView@th105@@QAEXI@Z',
        '?dispatch_character_wave_handle@YoumuUpdateOwnerView@th105@@QAEXI@Z',
        '?dispatch_character_wave_handle@YukariActionEntryView@th105@@QAEXI@Z',
        '?dispatch_character_wave_handle@YukariActionStateView@th105@@QAEXI@Z',
        '?dispatch_character_wave_handle@YukariControlModeView@th105@@QAEXI@Z',
        '?dispatch_character_wave_handle@YukariUpdateOwnerView@th105@@QAEXI@Z',
        '?dispatch_character_wave_handle@YuyukoActionEntryView@th105@@QAEXI@Z',
        '?dispatch_character_wave_handle@YuyukoActionStateView@th105@@QAEXI@Z',
        '?dispatch_character_wave_handle@YuyukoControlModeView@th105@@QAEXI@Z',
        '?dispatch_character_wave_handle@YuyukoUpdateOwnerView@th105@@QAEXI@Z',
    )),
    *((view, '?stage_surface_height_at_x@th105@@YIMPAUFighter@1@@Z') for view in (  # 0x00435D60
        '?alice_stage_surface_height_at_x@th105@@YIMPAVAliceFighterActionStateView@1@@Z',
        '?aya_stage_surface_height_at_x@th105@@YIMPAVAyaObjectActionView@1@@Z',
        '?aya_surface@th105@@YIMPAVAyaActionStateView@1@@Z',
        '?komachi_surface@th105@@YIMPAVKomachiActionStateView@1@@Z',
        '?marisa_surface@th105@@YIMPAVMarisaActionStateView@1@@Z',
        '?patchouli_surface@th105@@YIMPAVPatchouliActionStateView@1@@Z',
        '?reimu_stage_surface_height_at_x@th105@@YIMPAVReimuActionStatePreludeView@1@@Z',
        '?remilia_surface@th105@@YIMPAVRemiliaActionStateView@1@@Z',
        '?sakuya_surface@th105@@YIMPAVSakuyaActionStateView@1@@Z',
        '?stage_height@IkuObjectEntryView@th105@@QAEMXZ',
        '?stage_height@KomachiObjectEntryView@th105@@QAEMXZ',
        '?stage_height@PatchouliObjectEntryView@th105@@QAEMXZ',
        '?stage_height@TenshiObjectEntryView@th105@@QAEMXZ',
        '?stage_height@YukariObjectEntryView@th105@@QAEMXZ',
        '?stage_surface_height@AliceObjectUpdateView@th105@@QAEMXZ',
        '?stage_surface_height@IkuObjectUpdateView@th105@@QAEMXZ',
        '?stage_surface_height@IkuUpdateFighterView@th105@@QAEMXZ',
        '?stage_surface_height@KomachiObjectUpdateView@th105@@QAEMXZ',
        '?stage_surface_height@MarisaObjectUpdateView@th105@@QAEMXZ',
        '?stage_surface_height@PatchouliObjectUpdateView@th105@@QAEMXZ',
        '?stage_surface_height@SakuyaObjectUpdateView@th105@@QAEMXZ',
        '?stage_surface_height@SuikaObjectUpdateView@th105@@QAEMXZ',
        '?stage_surface_height@TenshiObjectUpdateView@th105@@QAEMXZ',
        '?stage_surface_height@TenshiUpdateFighterView@th105@@QAEMXZ',
        '?stage_surface_height@UdongeObjectUpdateView@th105@@QAEMXZ',
        '?stage_surface_height@YukariObjectUpdateView@th105@@QAEMXZ',
        '?stage_surface_height@YukariUpdateOwnerView@th105@@QAEMXZ',
        '?stage_surface_height@YuyukoObjectUpdateView@th105@@QAEMXZ',
        '?stage_surface_height_at_x@RemiliaObjectUpdateView@th105@@QAEMXZ',
        '?stage_surface_height_at_x@YoumuObjectUpdateView@th105@@QAEMXZ',
        '?stage_surface_height_at_x@th105@@YIMPAVIkuActionStateView@1@@Z',
        '?stage_surface_height_at_x@th105@@YIMPAVPatchouliActionEntryView@1@@Z',
        '?stage_surface_height_at_x@th105@@YIMPAVYoumuActionStateView@1@@Z',
        '?suika_surface@th105@@YIMPAVSuikaActionStateView@1@@Z',
        '?tenshi_surface@th105@@YIMPAVTenshiActionStateView@1@@Z',
        '?udonge_surface@th105@@YIMPAVUdongeActionStateView@1@@Z',
        '?yukari_surface@th105@@YIMPAVYukariActionStateView@1@@Z',
        '?yuyuko_surface@th105@@YIMPAVYuyukoActionStateView@1@@Z',
    )),
    *((view, '?face_opponent_and_flip_horizontal_velocity@FighterFaceFlipView@th105@@QAEXXZ') for view in (  # 0x00478E60
        '?face_opponent_and_flip_horizontal_velocity@AliceControlModeView@th105@@QAEXXZ',
        '?face_opponent_and_flip_horizontal_velocity@AliceFighterActionStateView@th105@@QAEXXZ',
        '?face_opponent_and_flip_horizontal_velocity@AyaControlModeView@th105@@QAEXXZ',
        '?face_opponent_and_flip_horizontal_velocity@IkuActionStateView@th105@@QAEXXZ',
        '?face_opponent_and_flip_horizontal_velocity@IkuControlModeView@th105@@QAEXXZ',
        '?face_opponent_and_flip_horizontal_velocity@KomachiControlModeView@th105@@QAEXXZ',
        '?face_opponent_and_flip_horizontal_velocity@MarisaActionEntryView@th105@@QAEXXZ',
        '?face_opponent_and_flip_horizontal_velocity@MarisaControlModeView@th105@@QAEXXZ',
        '?face_opponent_and_flip_horizontal_velocity@PatchouliControlModeView@th105@@QAEXXZ',
        '?face_opponent_and_flip_horizontal_velocity@ReimuActionStatePreludeView@th105@@QAEXXZ',
        '?face_opponent_and_flip_horizontal_velocity@ReimuControlModeView@th105@@QAEXXZ',
        '?face_opponent_and_flip_horizontal_velocity@RemiliaControlModeView@th105@@QAEXXZ',
        '?face_opponent_and_flip_horizontal_velocity@SakuyaControlModeView@th105@@QAEXXZ',
        '?face_opponent_and_flip_horizontal_velocity@SuikaControlModeView@th105@@QAEXXZ',
        '?face_opponent_and_flip_horizontal_velocity@TenshiActionEntryView@th105@@QAEXXZ',
        '?face_opponent_and_flip_horizontal_velocity@TenshiControlModeView@th105@@QAEXXZ',
        '?face_opponent_and_flip_horizontal_velocity@UdongeControlModeView@th105@@QAEXXZ',
        '?face_opponent_and_flip_horizontal_velocity@YoumuActionStateView@th105@@QAEXXZ',
        '?face_opponent_and_flip_horizontal_velocity@YoumuControlModeView@th105@@QAEXXZ',
        '?face_opponent_and_flip_horizontal_velocity@YukariControlModeView@th105@@QAEXXZ',
        '?face_opponent_and_flip_horizontal_velocity@YuyukoControlModeView@th105@@QAEXXZ',
        '?flip@AyaActionStateView@th105@@QAEXXZ',
        '?flip@KomachiActionStateView@th105@@QAEXXZ',
        '?flip@MarisaActionStateView@th105@@QAEXXZ',
        '?flip@PatchouliActionStateView@th105@@QAEXXZ',
        '?flip@RemiliaActionStateView@th105@@QAEXXZ',
        '?flip@SakuyaActionStateView@th105@@QAEXXZ',
        '?flip@SuikaActionStateView@th105@@QAEXXZ',
        '?flip@TenshiActionStateView@th105@@QAEXXZ',
        '?flip@UdongeActionStateView@th105@@QAEXXZ',
        '?flip@YukariActionStateView@th105@@QAEXXZ',
        '?flip@YuyukoActionStateView@th105@@QAEXXZ',
    )),
    *((view, '?advance_frame_and_dispatch@CharacterObjectRuntime@th105@@QAEEXZ') for view in (  # 0x004351C0
        '?advance@AyaActionStateView@th105@@QAEEXZ',
        '?advance@KomachiActionStateView@th105@@QAEEXZ',
        '?advance@MarisaActionStateView@th105@@QAEEXZ',
        '?advance@PatchouliActionStateView@th105@@QAEEXZ',
        '?advance@RemiliaActionStateView@th105@@QAEEXZ',
        '?advance@SakuyaActionStateView@th105@@QAEEXZ',
        '?advance@SuikaActionStateView@th105@@QAEEXZ',
        '?advance@TenshiActionStateView@th105@@QAEEXZ',
        '?advance@UdongeActionStateView@th105@@QAEEXZ',
        '?advance@YukariActionStateView@th105@@QAEEXZ',
        '?advance@YuyukoActionStateView@th105@@QAEEXZ',
        '?advance_frame@AliceObjectUpdateView@th105@@QAEEXZ',
        '?advance_frame@IkuObjectUpdateView@th105@@QAEEXZ',
        '?advance_frame@KomachiObjectUpdateView@th105@@QAEEXZ',
        '?advance_frame@MarisaObjectUpdateView@th105@@QAEEXZ',
        '?advance_frame@PatchouliObjectUpdateView@th105@@QAEEXZ',
        '?advance_frame@RemiliaObjectUpdateView@th105@@QAEEXZ',
        '?advance_frame@SuikaObjectUpdateView@th105@@QAEEXZ',
        '?advance_frame@TenshiObjectUpdateView@th105@@QAEEXZ',
        '?advance_frame@UdongeObjectUpdateView@th105@@QAEEXZ',
        '?advance_frame@YoumuObjectUpdateView@th105@@QAEEXZ',
        '?advance_frame@YukariObjectUpdateView@th105@@QAEEXZ',
        '?advance_frame@YuyukoObjectUpdateView@th105@@QAEEXZ',
        '?advance_frame_and_dispatch@AliceFighterActionStateView@th105@@QAEEXZ',
        '?advance_frame_and_dispatch@AyaActionEntryView@th105@@QAEEXZ',
        '?advance_frame_and_dispatch@AyaObjectActionView@th105@@QAEEXZ',
        '?advance_frame_and_dispatch@IkuActionStateView@th105@@QAEEXZ',
        '?advance_frame_and_dispatch@ReimuActionStatePreludeView@th105@@QAEEXZ',
        '?advance_frame_and_dispatch@YoumuActionStateView@th105@@QAEEXZ',
        '?advance_frame_and_dispatch@YukariActionEntryView@th105@@QAEEXZ',
    )),
    *((view, '?emit_fighter_effect_433cc0@Fighter@th105@@QAEXHMMHH@Z') for view in (  # 0x00435240
        '?emit_fighter_effect_433cc0@CharacterObjectEffectEmitter@th105@@QAEXHMMHH@Z',
        '?emit_fighter_effect_433cc0@IkuObjectUpdateView@th105@@QAEXHMMHH@Z',
        '?emit_fighter_effect_433cc0@YuyukoObjectUpdateView@th105@@QAEXHMMHH@Z',
    )),
    *((view, '?set_velocity_polar@CharacterObjectRuntime@th105@@QAEXMM@Z') for view in (  # 0x00435160
        '?oriented_components@RemiliaActionScratch@th105@@QAEXMM@Z',
        '?oriented_components@SuikaActionScratch@th105@@QAEXMM@Z',
        '?set_components@AliceEntryMotionView@th105@@QAEXMM@Z',
        '?set_components@AliceUpdateMotionView@th105@@QAEXMM@Z',
        '?set_components@IkuEntryMotionView@th105@@QAEXMM@Z',
        '?set_components@IkuUpdateMotionView@th105@@QAEXMM@Z',
        '?set_components@KomachiEntryMotionView@th105@@QAEXMM@Z',
        '?set_components@KomachiUpdateMotionView@th105@@QAEXMM@Z',
        '?set_components@MarisaEntryMotionView@th105@@QAEXMM@Z',
        '?set_components@MarisaUpdateMotionView@th105@@QAEXMM@Z',
        '?set_components@PatchouliEntryMotionView@th105@@QAEXMM@Z',
        '?set_components@PatchouliUpdateMotionView@th105@@QAEXMM@Z',
        '?set_components@RemiliaEntryMotionView@th105@@QAEXMM@Z',
        '?set_components@RemiliaUpdateMotionView@th105@@QAEXMM@Z',
        '?set_components@SuikaEntryMotionView@th105@@QAEXMM@Z',
        '?set_components@SuikaUpdateMotionView@th105@@QAEXMM@Z',
        '?set_components@TenshiEntryMotionView@th105@@QAEXMM@Z',
        '?set_components@TenshiUpdateMotionView@th105@@QAEXMM@Z',
        '?set_components@UdongeEntryMotionView@th105@@QAEXMM@Z',
        '?set_components@UdongeUpdateMotionView@th105@@QAEXMM@Z',
        '?set_components@YoumuUpdateMotionView@th105@@QAEXMM@Z',
        '?set_components@YukariEntryMotionView@th105@@QAEXMM@Z',
        '?set_components@YukariUpdateMotionView@th105@@QAEXMM@Z',
        '?set_components@YuyukoEntryMotionView@th105@@QAEXMM@Z',
        '?set_components@YuyukoUpdateMotionView@th105@@QAEXMM@Z',
        '?set_oriented_components@AyaActionScratch@th105@@QAEXMM@Z',
        '?set_oriented_components@SakuyaActionScratch@th105@@QAEXMM@Z',
        '?set_velocity_polar@FighterActionScratchView@th105@@QAEXMM@Z',
    )),
    *((view, '?dispatch_indexed_event_member@FighterLandingTransitionView@th105@@QAEXI@Z') for view in (  # 0x004359F0
        '?dispatch_event@PatchouliActionEntryView@th105@@QAEXI@Z',
        '?dispatch_event@ReimuFinalizationView@th105@@QAEXI@Z',
        '?dispatch_event@YoumuFighterActionEntryView@th105@@QAEXI@Z',
        '?dispatch_event@YukariActionEntryView@th105@@QAEXI@Z',
        '?dispatch_indexed_event_member@AliceActionEntryView@th105@@QAEXI@Z',
        '?dispatch_indexed_event_member@AliceFighterActionStateView@th105@@QAEXI@Z',
        '?dispatch_indexed_event_member@AliceUpdateOwnerView@th105@@QAEXI@Z',
        '?dispatch_indexed_event_member@IkuActionStateView@th105@@QAEXI@Z',
        '?dispatch_indexed_event_member@KomachiActionEntryView@th105@@QAEXI@Z',
        '?dispatch_indexed_event_member@ReimuActionStatePreludeView@th105@@QAEXI@Z',
        '?dispatch_indexed_event_member@ReimuObjectOwnerSpawnView@th105@@QAEXI@Z',
        '?dispatch_indexed_event_member@UdongeActionEntryView@th105@@QAEXI@Z',
        '?dispatch_indexed_event_member@YoumuActionStateView@th105@@QAEXI@Z',
        '?event@AyaActionStateView@th105@@QAEXI@Z',
        '?event@KomachiActionStateView@th105@@QAEXI@Z',
        '?event@MarisaActionStateView@th105@@QAEXI@Z',
        '?event@PatchouliActionStateView@th105@@QAEXI@Z',
        '?event@RemiliaActionStateView@th105@@QAEXI@Z',
        '?event@SakuyaActionStateView@th105@@QAEXI@Z',
        '?event@SuikaActionStateView@th105@@QAEXI@Z',
        '?event@TenshiActionStateView@th105@@QAEXI@Z',
        '?event@UdongeActionStateView@th105@@QAEXI@Z',
        '?event@YukariActionStateView@th105@@QAEXI@Z',
        '?event@YuyukoActionStateView@th105@@QAEXI@Z',
    )),
    *((view, '?publish_battle_layout_scalar@FighterLandingTransitionView@th105@@QAEXM@Z') for view in (  # 0x004359D0
        '?layout@AyaActionStateView@th105@@QAEXM@Z',
        '?layout@KomachiActionStateView@th105@@QAEXM@Z',
        '?layout@PatchouliActionStateView@th105@@QAEXM@Z',
        '?layout@RemiliaActionStateView@th105@@QAEXM@Z',
        '?layout@SakuyaActionStateView@th105@@QAEXM@Z',
        '?layout@SuikaActionStateView@th105@@QAEXM@Z',
        '?layout@TenshiActionStateView@th105@@QAEXM@Z',
        '?layout@UdongeActionStateView@th105@@QAEXM@Z',
        '?layout@YukariActionStateView@th105@@QAEXM@Z',
        '?publish_battle_layout_scalar@AliceObjectUpdateView@th105@@QAEXM@Z',
        '?publish_battle_layout_scalar@KomachiUpdateOwnerView@th105@@QAEXM@Z',
        '?publish_battle_layout_scalar@PatchouliObjectUpdateView@th105@@QAEXM@Z',
        '?publish_battle_layout_scalar@ReimuActionStatePreludeView@th105@@QAEXM@Z',
        '?publish_battle_layout_scalar@ReimuObject@reimu_object_model@th105@@QAEXM@Z',
        '?publish_battle_layout_scalar@SuikaObjectUpdateView@th105@@QAEXM@Z',
        '?publish_battle_layout_scalar@SuikaUpdateOwnerView@th105@@QAEXM@Z',
        '?publish_battle_layout_scalar@UdongeActionEntryView@th105@@QAEXM@Z',
        '?publish_battle_layout_scalar@YoumuActionStateView@th105@@QAEXM@Z',
        '?publish_layout_scalar@ReimuFinalizationView@th105@@QAEXM@Z',
        '?publish_layout_scalar@TenshiObjectUpdateView@th105@@QAEXM@Z',
        '?publish_layout_scalar@TenshiUpdateFighterView@th105@@QAEXM@Z',
        '?publish_layout_scalar@YukariActionEntryView@th105@@QAEXM@Z',
        '?publish_layout_scalar@YukariUpdateOwnerView@th105@@QAEXM@Z',
    )),
    *((view, '?reset_fighter_action_scratch@FighterActionScratch@th105@@QAEXXZ') for view in (  # 0x00435110
        '?reset@AliceFighterScratchView@th105@@QAEXXZ',
        '?reset@AyaActionScratch@th105@@QAEXXZ',
        '?reset@AyaEntryScratchView@th105@@QAEXXZ',
        '?reset@FighterActionScratchView@th105@@QAEXXZ',
        '?reset@IkuEntryScratchView@th105@@QAEXXZ',
        '?reset@KomachiActionScratch@th105@@QAEXXZ',
        '?reset@KomachiEntryScratchView@th105@@QAEXXZ',
        '?reset@MarisaActionScratch@th105@@QAEXXZ',
        '?reset@MarisaEntryScratchView@th105@@QAEXXZ',
        '?reset@PatchouliActionScratch@th105@@QAEXXZ',
        '?reset@PatchouliEntryScratchView@th105@@QAEXXZ',
        '?reset@RemiliaActionScratch@th105@@QAEXXZ',
        '?reset@SakuyaActionScratch@th105@@QAEXXZ',
        '?reset@SuikaActionScratch@th105@@QAEXXZ',
        '?reset@TenshiActionScratch@th105@@QAEXXZ',
        '?reset@UdongeActionScratch@th105@@QAEXXZ',
        '?reset@YukariActionScratch@th105@@QAEXXZ',
        '?reset@YukariEntryScratchView@th105@@QAEXXZ',
        '?reset@YuyukoActionScratch@th105@@QAEXXZ',
        '?reset_fighter_action_scratch@FighterActionScratchView@th105@@QAEXXZ',
        '?reset_fighter_action_scratch@IkuActionScratchView@th105@@QAEXXZ',
        '?reset_fighter_action_scratch@ReimuRecoverySpriteView@th105@@QAEXXZ',
    )),
    *((view, '?has_crossed_stage_surface_while_descending@FighterLandingTransitionView@th105@@QAEHXZ') for view in (  # 0x005F9310
        '?crossed@AyaActionStateView@th105@@QAEHXZ',
        '?crossed@KomachiActionStateView@th105@@QAEHXZ',
        '?crossed@MarisaActionStateView@th105@@QAEHXZ',
        '?crossed@PatchouliActionStateView@th105@@QAEHXZ',
        '?crossed@RemiliaActionStateView@th105@@QAEHXZ',
        '?crossed@SakuyaActionStateView@th105@@QAEHXZ',
        '?crossed@SuikaActionStateView@th105@@QAEHXZ',
        '?crossed@TenshiActionStateView@th105@@QAEHXZ',
        '?crossed@UdongeActionStateView@th105@@QAEHXZ',
        '?crossed@YukariActionStateView@th105@@QAEHXZ',
        '?crossed@YuyukoActionStateView@th105@@QAEHXZ',
        '?has_crossed_stage_surface_while_descending@AliceFighterActionStateView@th105@@QAEHXZ',
        '?has_crossed_stage_surface_while_descending@AyaObjectActionView@th105@@QAEHXZ',
        '?has_crossed_stage_surface_while_descending@IkuActionStateView@th105@@QAEHXZ',
        '?has_crossed_stage_surface_while_descending@MarisaActionEntryView@th105@@QAEHXZ',
        '?has_crossed_stage_surface_while_descending@PatchouliObjectUpdateView@th105@@QAEHXZ',
        '?has_crossed_stage_surface_while_descending@ReimuActionStatePreludeView@th105@@QAEHXZ',
        '?has_crossed_stage_surface_while_descending@ReimuObject@reimu_object_model@th105@@QAEHXZ',
        '?has_crossed_stage_surface_while_descending@YoumuActionStateView@th105@@QAEHXZ',
    )),
    *((view, '?copy_action_word_176_to_174@Fighter@th105@@QAEXXZ') for view in (  # 0x0045B250
        '?copy_action_word@AyaActionStateView@th105@@QAEXXZ',
        '?copy_action_word@SakuyaActionStateView@th105@@QAEXXZ',
        '?copy_action_word_176_to_174@AliceFighterActionStateView@th105@@QAEXXZ',
        '?copy_action_word_176_to_174@IkuActionStateView@th105@@QAEXXZ',
        '?copy_action_word_176_to_174@PatchouliActionEntryView@th105@@QAEXXZ',
        '?copy_action_word_176_to_174@ReimuActionStatePreludeView@th105@@QAEXXZ',
        '?copy_action_word_176_to_174@ReimuFinalizationView@th105@@QAEXXZ',
        '?copy_action_word_176_to_174@YoumuActionStateView@th105@@QAEXXZ',
        '?copy_health@KomachiActionStateView@th105@@QAEXXZ',
        '?copy_health@MarisaActionStateView@th105@@QAEXXZ',
        '?copy_health@PatchouliActionStateView@th105@@QAEXXZ',
        '?copy_health@RemiliaActionStateView@th105@@QAEXXZ',
        '?copy_health@SuikaActionStateView@th105@@QAEXXZ',
        '?copy_health@TenshiActionStateView@th105@@QAEXXZ',
        '?copy_health@UdongeActionStateView@th105@@QAEXXZ',
        '?copy_health@YukariActionStateView@th105@@QAEXXZ',
        '?copy_health@YuyukoActionStateView@th105@@QAEXXZ',
    )),
    *((view, '?finalize_sequence_entry_45bb10@Fighter@th105@@QAEXH@Z') for view in (  # 0x0045D110
        '?finalize@AyaActionStateView@th105@@QAEXH@Z',
        '?finalize@KomachiActionStateView@th105@@QAEXH@Z',
        '?finalize@MarisaActionStateView@th105@@QAEXH@Z',
        '?finalize@PatchouliActionStateView@th105@@QAEXH@Z',
        '?finalize@RemiliaActionStateView@th105@@QAEXH@Z',
        '?finalize@SakuyaActionStateView@th105@@QAEXH@Z',
        '?finalize@SuikaActionStateView@th105@@QAEXH@Z',
        '?finalize@TenshiActionStateView@th105@@QAEXH@Z',
        '?finalize@UdongeActionStateView@th105@@QAEXH@Z',
        '?finalize@YukariActionStateView@th105@@QAEXH@Z',
        '?finalize@YuyukoActionStateView@th105@@QAEXH@Z',
        '?finalize_sequence_entry@AliceFighterActionStateView@th105@@QAEXH@Z',
        '?finalize_sequence_entry@IkuActionStateView@th105@@QAEXH@Z',
        '?finalize_sequence_entry@PatchouliActionEntryView@th105@@QAEXH@Z',
        '?finalize_sequence_entry@ReimuActionStatePreludeView@th105@@QAEXH@Z',
        '?finalize_sequence_entry@ReimuFinalizationView@th105@@QAEXH@Z',
        '?finalize_sequence_entry@YoumuActionStateView@th105@@QAEXH@Z',
    )),
    *((view, '?publish_texture_state@FighterTextureStateView@th105@@QAEXCF@Z') for view in (  # 0x0045F560
        '?publish_texture_state@AliceFighterActionStateView@th105@@QAEXCF@Z',
        '?publish_texture_state@IkuActionStateView@th105@@QAEXCF@Z',
        '?publish_texture_state@PatchouliActionEntryView@th105@@QAEXCF@Z',
        '?publish_texture_state@ReimuActionStatePreludeView@th105@@QAEXCF@Z',
        '?publish_texture_state@ReimuFinalizationView@th105@@QAEXCF@Z',
        '?publish_texture_state@YoumuActionStateView@th105@@QAEXCF@Z',
        '?texture@AyaActionStateView@th105@@QAEXCF@Z',
        '?texture@KomachiActionStateView@th105@@QAEXCF@Z',
        '?texture@MarisaActionStateView@th105@@QAEXCF@Z',
        '?texture@PatchouliActionStateView@th105@@QAEXCF@Z',
        '?texture@RemiliaActionStateView@th105@@QAEXCF@Z',
        '?texture@SakuyaActionStateView@th105@@QAEXCF@Z',
        '?texture@SuikaActionStateView@th105@@QAEXCF@Z',
        '?texture@TenshiActionStateView@th105@@QAEXCF@Z',
        '?texture@UdongeActionStateView@th105@@QAEXCF@Z',
        '?texture@YukariActionStateView@th105@@QAEXCF@Z',
        '?texture@YuyukoActionStateView@th105@@QAEXCF@Z',
    )),
    *((view, '?hide_profile_message@th105@@YAXXZ') for view in (
        '?hide_profile_message_43f8d0@ConnectJoinStateView@th105@@QAEXXZ',
        '?hide_profile_message_43f8d0@CMenuConnectStateRuntimeView@th105@@AAEXXZ',
    )),  # 0x0043F8D0; receiver unused
    ('?read_clipboard@ClipboardModulePathView@th105@@QAEXPADI@Z',
     '?read_clipboard_ansi@th105@@YGXPADI@Z'),  # 0x0040D160; receiver unused, callee pops both args
    ('_endpoint_edit_buttons', '_get_combined_menu_input_counters'),  # 0x0043B030
    ('_connect_history_buttons', '_get_combined_menu_input_counters'),  # 0x0043B030
    *((view, '?assign@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@PBDI@Z') for view in (
        '?assign_bytes@EndpointAssignView@th105@@QAEXPBDI@Z',
        '?assign_bytes@ConnectStringAssignView@th105@@QAEXPBDI@Z',
    )),  # 0x004021C0
    *((f'?parse_endpoint@{view}@th105@@QAEXABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z',
       '?parse_endpoint_442e30@CMenuConnectEndpointParseView@th105@@QAEXABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z')
      for view in ('ConnectMainStateView', 'ConnectEndpointSelectionView')),  # 0x00442E30
    ('?reset_host_editor@ConnectMainStateView@th105@@QAEIXZ',
     '?reset_state_4422f0@CMenuConnectStateRuntimeView@th105@@QAEIXZ'),  # 0x004422F0
    ('?begin_endpoint_edit@ConnectMainStateView@th105@@QAEXXZ',
     '?begin_endpoint_edit@ConnectEndpointSelectionView@th105@@QAEXXZ'),  # 0x00442390
    ('?load_address_list@ConnectMainStateView@th105@@QAE_NXZ',
     '?load_address_list_443130@CMenuConnectAddressListView@th105@@QAE_NXZ'),  # 0x00443130
    ('?load_history_list@ConnectMainStateView@th105@@QAE_NXZ',
     '?load_history_list_4434b0@CMenuConnectHistoryListView@th105@@QAE_NXZ'),  # 0x004434B0
    ('?edit_combined_digits@ConnectEndpointActionView@th105@@QAEHXZ',
     '?update@ConnectDigitEditorView@th105@@QAEHXZ'),  # 0x00441E10
    ('?update_address@CMenuConnectStateRuntimeView@th105@@AAEHXZ',
     '?update_port@ConnectDigitEditorView@th105@@QAEHXZ'),  # 0x00441BD0
    ('?select_history@ConnectEndpointActionView@th105@@QAEHXZ',
     '?update_history_selection@ConnectEndpointSelectionView@th105@@QAEHXZ'),  # 0x00443030
    ('?update_endpoint_digits@ConnectJoinStateView@th105@@QAEXXZ',
     '?update_digits_action@ConnectEndpointActionView@th105@@QAEXXZ'),  # 0x00442CE0
    ('?update_endpoint_history@ConnectJoinStateView@th105@@QAEXXZ',
     '?update_history_action@ConnectEndpointActionView@th105@@QAEXXZ'),  # 0x004430D0
    ('?update_endpoint_clipboard@ConnectJoinStateView@th105@@QAEXXZ',
     '?update_clipboard_action@ConnectEndpointActionView@th105@@QAEXXZ'),  # 0x004424D0
    ('?finish_transition@ConnectJoinStateView@th105@@QAEXXZ',
     '?finish_transition_443d70@CMenuConnectHistoryView@th105@@QAEXXZ'),  # 0x00443D70
    ('?status@JoinStatusView@th105@@QAEHXZ', '?status@NetworkSendStateView@th105@@QAEHXZ'),  # 0x00415D50
    ('_close_config_menu', '?close_config_menu@th105@@YAXXZ'),  # 0x0043CDD0
    ('?configure_412e10@ConnectStatusRuntimeView@th105@@QAE_NPBUConnectKey16@2@H@Z',
     '?initialize@NetworkUdpInitializeView@th105@@QAE_NPBUNetworkInitializeKey16@2@H@Z'),  # 0x00412E10
    ('?send_415340@ConnectStatusRuntimeView@th105@@QAEDPBDGPBUConnectPacket40@2@G@Z',
     '?start_connection@NetworkWinsockReceiveView@th105@@QAEDPBDGPBXG@Z'),  # 0x00415340
    *((f'?{name}@th105@@YAPAUConnectSessionRuntimeView@1@XZ',
       f'?{name}@th105@@YAPAUCNetworkBase@1@XZ')
      for name in ('create_connect_session', 'create_connect_client')),  # 0x0043CE00/0x0043CE80
    ('?hide_profile_message_43f8d0@CMenuConnect@th105@@AAEXXZ',
     '?hide_profile_message@th105@@YAXXZ'),  # 0x0043F8D0; receiver unused
    ('?g_connect_profile_list@th105@@3UConnectProfileListView@1@A',
     '?g_profile_ui_files@th105@@3VCProfileList@1@A'),  # 0x006FD2C8
    ('?shutdown@ConnectProfileListView@th105@@QAEXXZ', '?shutdown@CFileList@th105@@UAEXXZ'),  # 0x0043A0A0
    ('?update_state_zero@CMenuConnect@th105@@AAE_NXZ',
     '?update_main_state@ConnectMainStateView@th105@@QAE_NXZ'),  # 0x00444830
    ('?update_state_one@CMenuConnect@th105@@AAE_NXZ',
     '?update_state_one@CMenuConnectStateRuntimeView@th105@@QAE_NXZ'),  # 0x00442790
    ('?update_state_middle@CMenuConnect@th105@@AAE_NXZ',
     '?update_join_state@ConnectJoinStateView@th105@@QAE_NXZ'),  # 0x00444490
    ('?update_state_six@CMenuConnect@th105@@AAE_NXZ',
     '?update_state_six@CMenuConnectStateRuntimeView@th105@@QAE_NXZ'),  # 0x004428E0
    ('?select_filter@CProfileDeckEdit@th105@@AAEXC@Z',
     '?select_filter@ProfileDeckFilterView@th105@@QAEXC@Z'),  # 0x00449E90
    ('?select_filter_449e90@DeckUpdateMenuView@th105@@QAEXE@Z',
     '?select_filter@ProfileDeckFilterView@th105@@QAEXC@Z'),  # 0x00449E90; category is a byte
    *((view, '?show_record@ProfileDeckDisplayView@th105@@QAEXPAUSpellRecordView@2@@Z') for view in (
        '?show_record@CProfileDeckEdit@th105@@AAEXPAUSpellRecordView@2@@Z',
        '?show_record@ProfileDeckFilterView@th105@@QAEXPAUSpellRecordView@2@@Z',
        '?show_spell_record@DeckUpdateMenuView@th105@@QAEXPAUSpellRecordView@2@@Z',
    )),  # 0x00448B40
    ('?available_count@ProfileDeckFilterView@th105@@QAEHH@Z',
     '?available_count_for_index@CProfileDeckEdit@th105@@QAEHH@Z'),  # 0x00448DF0
    ('?g_profile_deck_font@th105@@3UTextFontOwner194@1@A', '_profile_editor_records'),  # 0x006FD0B8
    ('?update_confirmation@DeckUpdateMenuView@th105@@QAEHXZ', '_update_profile_confirmation'),  # 0x0043F870
    ('?update_message@DeckUpdateMenuView@th105@@QAEHXZ', '_update_profile_message'),  # 0x0043F6E0
    ('?save_to_profile@DeckUpdatePlayerView@th105@@QAEXPBD@Z',
     '?save_to_profile@PlayerSlotRecord@th105@@QAE_NPBD@Z'),  # 0x004317A0; AL ignored
    ('?render_profile_menu_footer@DeckFooterView@th105@@QAEXXZ',
     '?render_profile_menu_footer@Menu@th105@@IAEXXZ'),  # 0x0043F970
    ('_reset_profile_menu_data', '?initialize_default_player_profiles@th105@@YAXXZ'),  # 0x0043AF30
    ('_g_profile_name_list', '?g_profile_ui_files@th105@@3VCProfileList@1@A'),  # 0x006FD2C8
    ('?contains@ProfileNameList@th105@@QBE_NPBUMenuString@2@@Z',
     '?contains@CFileList@th105@@QBE_NPBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z'),  # 0x00439810
    ('?assign_bytes@ProfileReadStringAssignView@th105@@QAEXPBDI@Z',
     '?assign@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@PBDI@Z'),  # 0x004021C0
    *((view, '?assign@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@ABV12@II@Z') for view in (
        '?assign@MenuString@th105@@QAEAAU12@ABU12@II@Z',
        '?assign@MenuString@th105@@QAEAAU12@ABUProfileStringTemporary@2@II@Z',
    )),  # 0x004020D0
    *((view, '??$?HDU?$char_traits@D@std@@V?$allocator@D@1@@std@@YA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@0@ABV10@PBD@Z') for view in (
        '?concatenate_profile_string@@YA?AUProfileStringTemporary@th105@@ABUMenuString@2@PBD@Z',
        '?concatenate_profile_commit_string@th105@@YA?AUMenuString@1@ABU21@PBD@Z',
    )),  # 0x00408C40; all three return a checked 0x1C string via sret
    ('?concatenate_profile_prefix@th105@@YA?AUMenuString@1@PBDABU21@@Z',
     '??$?HDU?$char_traits@D@std@@V?$allocator@D@1@@std@@YA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@0@PBDABV10@@Z'),  # 0x00429970
    # Replay and result menus use the existing title options and replay input owners.
    ('?get_replay_header_service@th105@@YAPAUReplayHeaderServiceView@1@XZ',
     '?get_player2_input@th105@@YAPAUBattleInputGate@1@XZ'),  # 0x0043B060
    ('?load_recording@ReplayHeaderServiceView@th105@@QAE_NPBD@Z',
     '?load_battle_input_recording@BattleInputRecordingView@th105@@QAE_NPBD@Z'),  # 0x0042C5C0
    ('?load_texture@ResultTextureCall@th105@@QAE?AUDesignTextureHandle@2@PBDPAI1@Z',
     '?load_texture@TitleResourceManager@th105@@QAEPAIPAIPBD00@Z'),  # 0x00404C90
    ('?assign@StringAssignCallGate@th105@@QAEXPBDI@Z',
     '?assign@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@PBDI@Z'),  # 0x004021C0; same storage, result unused
    ('?battle_input_recording_format_marker@th105@@YAIXZ',
     '?get_current_replay_header_code@th105@@YAHXZ'),  # 0x0043AA40
    ('_prepare_result_match', '?prepare_title_match_mode@th105@@YAXHH@Z'),  # 0x0043B8F0
    ('_prepare_scenario_match', '?prepare_scenario_match@th105@@YAXH@Z'),  # 0x0043AE90
    ('_get_scenario_name', '?character_key_to_name@th105@@YAPBDH@Z'),  # 0x0043BF80
    # Primary session vtables use the owner at offset zero. Return widths at
    # slots 15/16 are one byte in both implementations.
    ('?reset_runtime@CNetworkBase@th105@@UAEXXZ',
     '?reset_runtime@CNetworkBaseResetView@th105@@QAEXXZ'),  # 0x0043CA60
    ('?reset_runtime@CNetworkServer@th105@@UAEXXZ',
     '?reset_server@CNetworkServerSmallRuntimeView@th105@@QAEXXZ'),  # 0x0043CBD0
    ('?import_state@CNetworkServer@th105@@UAEXPBUNetworkStateRecord4C@2@@Z',
     '?import_state@CNetworkServerStateView@th105@@QAEXPBUNetworkStateRecord4C@2@@Z'),  # 0x0044FD80
    ('?import_state@CNetworkClient@th105@@UAEXPBUNetworkStateRecord4C@2@@Z',
     '?import_ack_info_tail@CNetworkClientPacketContinuationView@th105@@QAEXPBUNetworkStateRecord4C@2@@Z'),  # 0x0044E6D0
    ('?export_state@CNetworkServer@th105@@UAE_NPAUNetworkStateRecord4C@2@@Z',
     '?export_state@CNetworkServerStateView@th105@@QAE_NPAUNetworkStateRecord4C@2@@Z'),  # 0x0044FFE0
    ('?export_state@CNetworkClient@th105@@UAE_NPAUNetworkStateRecord4C@2@@Z',
     '?publish_snapshot@CNetworkClientPublishView@th105@@QAE_NPAUNetworkStateRecord4C@2@@Z'),  # 0x0044F390
    ('?send_ack_info_if_ready@CNetworkServer@th105@@UAEXXZ',
     '?send_ack_info_if_ready@CNetworkServerAckSenderView@th105@@QAEXXZ'),  # 0x0044FE30
    ('?send_ack_info_if_ready@CNetworkClient@th105@@UAEXXZ',
     '?send_ack_info_if_ready@CNetworkClientAckSenderView@th105@@QAEXXZ'),  # 0x0044F0F0
    ('?send_request_info@CNetworkServer@th105@@UAEXXZ',
     '?send_request_info@CNetworkServerRequestView@th105@@QAEXXZ'),  # 0x0044F7E0
    ('?send_request_info@CNetworkClient@th105@@UAEXXZ',
     '?send_request_info@CNetworkClientRequestView@th105@@QAEXXZ'),  # 0x0044E9A0
    ('?import_aux@CNetworkServer@th105@@UAEXPBX@Z',
     '?import_aux@CNetworkServerSmallRuntimeView@th105@@QAEXPBUNetworkAuxRecord39@2@@Z'),  # 0x0044FF90
    ('?import_aux@CNetworkClient@th105@@UAEXPBX@Z',
     '?import_snapshot@ClientImportView@th105@@UAEXPBVNetworkAckInfoPacket40@2@@Z'),  # 0x0044F200
    ('?publish_input@CNetworkServer@th105@@UAEXXZ',
     '?publish_input_frame@CNetworkServerInputPublishView@th105@@UAEXXZ'),  # 0x0044F9A0
    ('?publish_input@CNetworkClient@th105@@UAEXXZ',
     '?publish_input_value@CNetworkClientPrimaryStateView@th105@@QAEXXZ'),  # 0x0044ED10
    ('?consume_record@CNetworkServer@th105@@UAEXPBUNetworkReplayRecord24@2@@Z',
     '?consume_ack@CNetworkServerAckRecordView@th105@@QAEXPBUNetworkAckRecord24@2@@Z'),  # 0x0044F930
    ('?consume_record@CNetworkClient@th105@@UAEXPBUNetworkReplayRecord24@2@@Z',
     '?consume_sequence@CNetworkClientReplayView@th105@@QAEXPBUNetworkReplayRecord24@2@@Z'),  # 0x0044EDB0
    ('?maintain_endpoints@CNetworkServer@th105@@UAE_NXZ',
     '?maintain_endpoints@CNetworkServerSmallRuntimeView@th105@@QAE_NXZ'),  # 0x0044F8E0
    ('?maintain_endpoints@CNetworkClient@th105@@UAE_NXZ',
     '?advance_frame@ClientPacingView@th105@@UAE_NXZ'),  # 0x0044EAD0
    ('?sync_peer_state@CNetworkServer@th105@@UAEEE@Z',
     '?sync_peer_state@CNetworkServerPrimaryStateView@th105@@QAEEE@Z'),  # 0x0044F730
    ('?sync_peer_state@CNetworkClient@th105@@UAEEE@Z',
     '?sync_peer_state@CNetworkClientPrimaryStateView@th105@@QAEEE@Z'),  # 0x0044E8F0
    ('?set_state@CNetworkServer@th105@@UAEXC@Z',
     '?set_state@NetworkServerByteView@th105@@QAEXC@Z'),  # 0x0043CBA0
    ('?set_state@CNetworkClient@th105@@UAEXC@Z',
     '?set_state@NetworkClientByteView@th105@@QAEXC@Z'),  # 0x0043CD10
    ('?state@CNetworkServer@th105@@UBEHXZ',
     '?state@NetworkServerByteView@th105@@QBEHXZ'),  # 0x0043CBB0
    ('?state@CNetworkClient@th105@@UBEHXZ',
     '?state@NetworkClientByteView@th105@@QBEHXZ'),  # 0x0043CD20
    ('?update_delay@CNetworkServer@th105@@UAEXH@Z',
     '?update_adaptive_delay@CNetworkServerInputPublishView@th105@@UAEXH@Z'),  # 0x0044F550
    ('?read_status_byte@CNetworkServer@th105@@UBECXZ',
     '?read_byte_80@NetworkServerByteView@th105@@QBECXZ'),  # 0x0043CBC0
    ('?read_status_byte@CNetworkClient@th105@@UBECXZ',
     '?read_byte_81@NetworkClientByteView@th105@@QBECXZ'),  # 0x0043CD30
    ('?flush_send_state@CNetworkServer@th105@@UAEEXZ',
     '?flush_send_state@CNetworkServerPrimaryProtocolView@th105@@QAE_NXZ'),  # 0x0044F520
    ('?flush_send_state@CNetworkClient@th105@@UAEEXZ',
     '?send_state_ready@CNetworkClientPrimaryProtocolView@th105@@QAEEXZ'),  # 0x0044E730
    ('?send_state@CNetworkServer@th105@@UAEEXZ',
     '?send_state_or_terminate@CNetworkServerPrimaryProtocolView@th105@@QAEEXZ'),  # 0x0044F830
    ('?send_state@CNetworkClient@th105@@UAEEXZ',
     '?send_if_needed@CNetworkClientPrimaryProtocolView@th105@@QAE_NXZ'),  # 0x0044E750
    # These callback call sites already pass the +0x6DC secondary receiver.
    ('?dispatch_packet@ServerCallbacks@th105@@QAEXIPBEH@Z',
     '?dispatch_packet@CNetworkServerSecondaryDispatchView@th105@@UAEXIPBEH@Z'),  # 0x0044FB40
    ('?route_payload@ServerCallbacks@th105@@QAEHIPAHPBEHPAPAXPAG@Z',
     '?route_payload@CNetworkServerSecondaryRouteView@th105@@UAEHIPAHPBEHPAPAXPAG@Z'),  # 0x0044F600
    ('?configure@ClientCallbacks@th105@@QAEXHPBXH@Z',
     '?configure@CNetworkClientSecondaryView@th105@@UAEXHPBXH@Z'),  # 0x0044E7E0
    ('?set_option_bits@ClientCallbacks@th105@@QAEXH@Z',
     '?set_option_bits@CNetworkClientSecondaryView@th105@@UAEXH@Z'),  # 0x0044E840
    ('?dispatch_packet@ClientCallbacks@th105@@QAEXPBEH@Z',
     '?dispatch_packet@CNetworkClientSecondaryDispatchView@th105@@UAEXPBEH@Z'),  # 0x0044EE80
    ('?handle_request@ClientCallbacks@th105@@QAEXHPBXH@Z',
     '?handle_request@CNetworkClientSecondaryView@th105@@UAEXHPBUNetworkInboundReplay6@2@H@Z'),  # 0x0044EA30
    ('?route_payload@ClientCallbacks@th105@@QAEHHPAHPBEHPAPAXPAG@Z',
     '?route_payload@CNetworkClientSecondaryRouteView@th105@@UAEHHPAHPBEHPAPAXPAG@Z'),  # 0x0044E880
    ('?send_delay@ClientSendDelayView@th105@@QAEHE@Z',
     '?send_delay@CNetworkClientPrimaryProtocolView@th105@@QAEHE@Z'),  # 0x0044E9E0
    ('?publish_callback@NetworkWinsockState314CtorView@th105@@QAEXPAX@Z',
     '?publish_callback@NetworkSendStateView@th105@@QAEXPAX@Z'),  # 0x00413360
    ('?shutdown_412fd0@NetworkWinsockState314CtorView@th105@@QAEXXZ',
     '?shutdown_412fd0@NetworkWinsockPeerRemovalView@th105@@QAEXXZ'),  # 0x00412FD0
    ('?wait_for_exit@NetworkInitializeThread8@th105@@QAEXXZ',
     '?wait_for_exit@BattleThreadHandle@th105@@QAEXXZ'),  # 0x00414640
    ('?send_packet@NetworkServerPrimarySecondaryDispatchView@th105@@QAEXIPAXH@Z',
     '?send_packet@CNetworkServerPrimaryProtocolView@th105@@QAEXIPAVNetworkGenericPacket8@2@H@Z'),  # 0x0044F4E0
    ('?dispatch_secondary_request@NetworkServerPrimarySecondaryDispatchView@th105@@QAEXIPBVNetworkRequestReplay10@2@@Z',
     '?dispatch@DispatchOwner@th105@@QAEXIPBVNetworkRequestReplay10@2@@Z'),  # 0x0044E460
    ('?dispatch_secondary_request@NetworkClientOwnerSecondaryView@th105@@QAEXHPBX@Z',
     '?dispatch@DispatchOwner@th105@@QAEXIPBVNetworkRequestReplay10@2@@Z'),  # 0x0044E460
    ('?consume_replay@NetworkClientPrimarySecondaryDispatchView@th105@@QAEXPAVReplayPacket28@2@@Z',
     '?consume@ReplayConsumerView@th105@@QAEXPAUReplayInputPacketView@2@@Z'),  # 0x0044E210
    ('?send_simple_packet@NetworkClientPrimarySecondaryDispatchView@th105@@QAEHPAXH@Z',
     '?send_simple_packet@NetworkClientPacketOwnerView@th105@@QAEHPAVPacketSerializeView@2@H@Z'),  # 0x0044D770
    ('?send_scene_packet@NetworkClientPrimarySecondaryDispatchView@th105@@QAEHPAXH@Z',
     '?send_packet_with_result@CNetworkClientPacketContinuationView@th105@@QAEHPAVNetworkPacketWithResult8@2@H@Z'),  # 0x0044E6A0
    ('?reset_base@CNetworkServerSmallRuntimeView@th105@@QAEXXZ',
     '?reset_runtime@CNetworkBaseResetView@th105@@QAEXXZ'),  # 0x0043CA60
    ('?front_checked@ShortDeque8@th105@@QAEPAFXZ',
     '?front@?$deque@FV?$allocator@F@std@@@std@@QAEAAFXZ'),  # 0x004321B0
    ('?send@DispatchSend@th105@@QAEXIPBXIHPAI@Z',
     '?send_server@NetworkWinsockSendClientView@th105@@QAEXIPBXIIPAI@Z'),  # 0x00416B60
    ('?append@ReplayInputSinkView@th105@@QAEXG@Z',
     '?queue_control_word@BattleInputGateQueueView@th105@@QAEXI@Z'),  # 0x0042B270; low word
    # Client watch and replay use the same packet owner and synchronized input.
    ('?pump_watch@LoadingNetworkSessionView@th105@@QAEXXZ',
     '?pump_replay_request@NetworkClientPacketOwnerView@th105@@QAEXXZ'),  # 0x0044D880
    ('?pump_watch@BattleNetworkSessionView@th105@@QAEXXZ',
     '?pump_replay_request@NetworkClientPacketOwnerView@th105@@QAEXXZ'),  # 0x0044D880
    ('?prepare_watch_transition@BattleNetworkSessionView@th105@@QAEXXZ',
     '?save_replay_if_enabled@NetworkClientPacketOwnerView@th105@@QAEXXZ'),  # 0x0044E2C0
    ('?flush_replay_values@BattleNetworkUpdateSessionView@th105@@QAEXXZ',
     '?flush_replay_values@NetworkClientPacketOwnerView@th105@@QAEXXZ'),  # 0x0044D800
    ('?reset_locked@NetworkInputSinkView@th105@@QAEXXZ',
     '?reset_locked@NetworkReplayStateView@th105@@QAEXXZ'),  # 0x0044D700
    ('?append_replay_value@NetworkInputSinkView@th105@@QAEXG@Z',
     '?queue_control_word@BattleInputGateQueueView@th105@@QAEXI@Z'),  # 0x0042B270; low word
    ('?build_replay_filename@NetworkInputSinkView@th105@@QAEXPADPBD1@Z',
     '?build_filename@ReplayFilenameView@th105@@QAEHPADPBD1@Z'),  # 0x0042A560; return unused
    ('?save_replay@NetworkInputSinkView@th105@@QAEXPBD@Z',
     '?save_replay@ReplayInputStorageSaveView@th105@@QAEXPBD@Z'),  # 0x00428D90
    ('_compress_network_replay', '?encode_score_payload@th105@@YAIPBEIPAEI@Z'),  # 0x004067F0; AL
    ('_decompress_network_replay', '?decode_score_payload@th105@@YAIPBEIPAEI@Z'),  # 0x00406890; ignored result
    # The command and object views below keep the target's checked-deque,
    # input and spawn call boundaries. Spawn forwarding preserves all seven
    # dword argument slots; the manager consumes facing and layer as bytes.
    *((f'?{view}@{fighter}{kind}@th105@@{suffix}', owner)
      for fighter in ('Alice', 'Aya', 'Iku', 'Komachi', 'Marisa', 'Patchouli', 'Reimu', 'Remilia',
                      'Sakuya', 'Suika', 'Tenshi', 'Udonge', 'Youmu', 'Yukari', 'Yuyuko')
      for view, kind, suffix, owner, skip_yukari in (
        ('at', 'InputSequenceView', 'QAEPAFI@Z',
         '??A?$deque@UFighterSequenceSlot@th105@@V?$allocator@UFighterSequenceSlot@th105@@@std@@@std@@QAEAAUFighterSequenceSlot@th105@@I@Z', False),  # 0x004399C0
        ('pack_input', 'InputPolicyView', 'QAEHXZ',
         '?initialize_fighter_phase_631e0@th105@@YIXPAUFighter@1@@Z', False),  # 0x00464200
        ('gate493ac0', 'InputPolicyView', 'QAEEXZ',
         '?try_dispatch_signed_gate_actions_208_210@Fighter@th105@@QAEEXZ', False),  # 0x00493AC0
        ('gate493b40', 'InputPolicyView', 'QAEEXZ',
         '?try_dispatch_flagged_gate_actions_220_224@Fighter@th105@@QAEEXZ', False),  # 0x00493B40
        ('gate493c50', 'InputPolicyView', 'QAEEXZ',
         '?try_dispatch_flagged_gate_actions_225_226@Fighter@th105@@QAEEXZ', False),  # 0x00493C50
        ('finalize_command', 'InputPolicyView', 'QAEHHH@Z',
         '?set_action_and_finalize_command@Fighter@th105@@QAEXHH@Z', False),  # 0x00493D00
        ('command_window', 'InputPolicyView', 'QAEFF@Z',
         '?lookup_command_gate_value@Fighter@th105@@QAEFF@Z', False),  # 0x00493D40
        ('gate493d90', 'InputPolicyView', 'QAEEHH@Z',
         '?try_dispatch_threshold_gated_actions_208_210@Fighter@th105@@QAEEHH@Z', False),  # 0x00493D90
        ('gate493f90', 'InputPolicyView', 'QAEEHH@Z',
         '?try_dispatch_mirrored_gate_actions_200_201@Fighter@th105@@QAEEHH@Z', True),  # 0x00493F90
        ('gate4940e0', 'InputPolicyView', 'QAEEHHHH@Z',
         '?try_dispatch_action_202@Fighter@th105@@QAEEHHHH@Z', False),  # 0x004940E0
        ('gate4941d0', 'InputPolicyView', 'QAEEHHHH@Z',
         '?try_dispatch_action_203@Fighter@th105@@QAEEHHHH@Z', False),  # 0x004941D0
        ('gate4942c0', 'InputPolicyView', 'QAEEHHH@Z',
         '?try_dispatch_action_214_with_direction_angle@Fighter@th105@@QAEEHHH@Z', False),  # 0x004942C0
        ('gate494450', 'InputPolicyView', 'QAEEH@Z',
         '?try_dispatch_front_word_actions_690_696@Fighter@th105@@QAEEH@Z', False),  # 0x00494450
        ('pop_sequence', 'InputPolicyView', 'QAEXXZ',
         '?rotate_front_spell_sequence_entry_to_back@Fighter@th105@@QAEEXZ', False),  # 0x0045DDA0
        ('front_ready', 'InputPolicyView', 'QAEEC@Z',
         '?is_front_sequence_entry_ready_55a@Fighter@th105@@QAE_NC@Z', False),  # 0x0045D1B0
      ) if not (skip_yukari and fighter == 'Yukari')),
    *((view, '?spawn_owned_object_via_manager@FighterOwnedObjectSpawnView@th105@@QAEHHMMHHHH@Z') for view in (  # 0x00465190
        '?spawn@AyaActionStateView@th105@@QAEHHMMCHPBXH@Z',
        '?spawn@KomachiActionStateView@th105@@QAEHHMMCHPBXH@Z',
        '?spawn@MarisaActionStateView@th105@@QAEHHMMCHPBXH@Z',
        '?spawn@PatchouliActionStateView@th105@@QAEHHMMCHPBXH@Z',
        '?spawn@RemiliaActionStateView@th105@@QAEHHMMCCPBXH@Z',
        '?spawn@SakuyaActionStateView@th105@@QAEHHMMCHPBXH@Z',
        '?spawn@SuikaActionStateView@th105@@QAEHHMMCHPBXH@Z',
        '?spawn@TenshiActionStateView@th105@@QAEHHMMCHPBXH@Z',
        '?spawn@UdongeActionStateView@th105@@QAEHHMMCHPBXH@Z',
        '?spawn@YukariActionStateView@th105@@QAEHHMMCHPBXH@Z',
        '?spawn@YuyukoActionStateView@th105@@QAEHHMMCHPBXH@Z',
        '?spawn_owned@MarisaOwnerView@th105@@QAEHHMMEHPBIH@Z',
        '?spawn_owned@MarisaSpawnOwnerView@th105@@QAEHHMMEHPBXH@Z',
        '?spawn_owned@SakuyaObjectUpdateView@th105@@QAEHHMMHHPBIH@Z',
        '?spawn_owned_object@MarisaActionEntryView@th105@@QAEHHMMEHPAMH@Z',
        '?spawn_owned_object@ReimuFinalizationView@th105@@QAEHHMMHHHH@Z',
        '?spawn_owned_object@SuikaActionEntryView@th105@@QAEHHMMEHPAMH@Z',
        '?spawn_owned_object@TenshiActionEntryView@th105@@QAEHHMMEHPAMH@Z',
        '?spawn_owned_object@YoumuFighterActionEntryView@th105@@QAEHHMMEHPAMH@Z',
        '?spawn_owned_object@YukariActionEntryView@th105@@QAEHHMMEHPAMH@Z',
        '?spawn_owned_object_via_manager@AliceEventView@th105@@QAEHHMMHHHH@Z',
        '?spawn_owned_object_via_manager@AliceFighterActionStateView@th105@@QAEHHMMCHPBXH@Z',
        '?spawn_owned_object_via_manager@AyaEventView@th105@@QAEHHMMHHHH@Z',
        '?spawn_owned_object_via_manager@IkuActionStateView@th105@@QAEHHMMCHPBXH@Z',
        '?spawn_owned_object_via_manager@IkuControlModeView@th105@@QAEHHMMEHHH@Z',
        '?spawn_owned_object_via_manager@IkuEventView@th105@@QAEHHMMHHHH@Z',
        '?spawn_owned_object_via_manager@KomachiEventView@th105@@QAEHHMMHHHH@Z',
        '?spawn_owned_object_via_manager@MarisaEventView@th105@@QAEHHMMHHHH@Z',
        '?spawn_owned_object_via_manager@PatchouliControlModeView@th105@@QAEHHMMEHHH@Z',
        '?spawn_owned_object_via_manager@PatchouliEventView@th105@@QAEHHMMHHHH@Z',
        '?spawn_owned_object_via_manager@ReimuActionStatePreludeView@th105@@QAEHHMMCHHH@Z',
        '?spawn_owned_object_via_manager@ReimuActionStatePreludeView@th105@@QAEHHMMCHPBMH@Z',
        '?spawn_owned_object_via_manager@ReimuEventView@th105@@QAEHHMMHHHH@Z',
        '?spawn_owned_object_via_manager@ReimuObjectOwnerSpawnView@th105@@QAEHHMMHHHH@Z',
        '?spawn_owned_object_via_manager@RemiliaEventView@th105@@QAEHHMMHHHH@Z',
        '?spawn_owned_object_via_manager@SakuyaEventView@th105@@QAEHHMMHHHH@Z',
        '?spawn_owned_object_via_manager@SuikaEventView@th105@@QAEHHMMHHHH@Z',
        '?spawn_owned_object_via_manager@TenshiControlModeView@th105@@QAEHHMMEHHH@Z',
        '?spawn_owned_object_via_manager@TenshiEventView@th105@@QAEHHMMHHHH@Z',
        '?spawn_owned_object_via_manager@UdongeActionEntryView@th105@@QAEHHMMHHPBIH@Z',
        '?spawn_owned_object_via_manager@UdongeControlModeView@th105@@QAEHHMMHEHH@Z',
        '?spawn_owned_object_via_manager@UdongeEventView@th105@@QAEHHMMHHHH@Z',
        '?spawn_owned_object_via_manager@UdongeInputPolicyView@th105@@QAEHHMMHHHH@Z',
        '?spawn_owned_object_via_manager@YoumuActionStateView@th105@@QAEHHMMCCPBXH@Z',
        '?spawn_owned_object_via_manager@YoumuEventView@th105@@QAEHHMMHHHH@Z',
        '?spawn_owned_object_via_manager@YukariControlModeView@th105@@QAEHHMMEHHH@Z',
        '?spawn_owned_object_via_manager@YukariEventView@th105@@QAEHHMMHHHH@Z',
        '?spawn_owned_object_via_manager@YuyukoControlModeView@th105@@QAEHHMMEHHH@Z',
        '?spawn_owned_object_via_manager@YuyukoEventView@th105@@QAEHHMMHHHH@Z',
    )),
    *((view, '??A?$deque@UFighterSequenceSlot@th105@@V?$allocator@UFighterSequenceSlot@th105@@@std@@@std@@QAEAAUFighterSequenceSlot@th105@@I@Z') for view in (  # 0x004399C0
        '?at@AliceControlSequenceView@th105@@QAEPAFI@Z',
        '?at@AyaControlSequenceView@th105@@QAEPAFI@Z',
        '?at@IkuControlSequenceView@th105@@QAEPAFI@Z',
        '?at@PatchouliControlSequenceView@th105@@QAEPAFI@Z',
        '?at@ReimuControlSequenceView@th105@@QAEPAFI@Z',
        '?at@SakuyaControlSequenceView@th105@@QAEPAFI@Z',
        '?at@SuikaControlSequenceView@th105@@QAEPAFI@Z',
        '?at@TenshiControlSequenceView@th105@@QAEPAFI@Z',
        '?at@YukariControlSequenceView@th105@@QAEPAFI@Z',
        '?at@YuyukoControlSequenceView@th105@@QAEPAFI@Z',
        '?subscript@TenshiSequenceSlotsView@th105@@QAEPAFI@Z',
    )),
    *((view, '?emit_fighter_effect_433cc0@Fighter@th105@@QAEXHMMHH@Z') for view in (  # 0x00435240
        '?effect@AyaActionStateView@th105@@QAEXHMMEH@Z',
        '?effect@KomachiActionStateView@th105@@QAEXHMMEH@Z',
        '?effect@MarisaActionStateView@th105@@QAEXHMMEH@Z',
        '?effect@PatchouliActionStateView@th105@@QAEXHMMEH@Z',
        '?effect@RemiliaActionStateView@th105@@QAEXHMMEH@Z',
        '?effect@SakuyaActionStateView@th105@@QAEXHMMEH@Z',
        '?effect@SuikaActionStateView@th105@@QAEXHMMEH@Z',
        '?effect@TenshiActionStateView@th105@@QAEXHMMEH@Z',
        '?effect@UdongeActionStateView@th105@@QAEXHMMEH@Z',
        '?effect@YukariActionStateView@th105@@QAEXHMMEH@Z',
        '?effect@YuyukoActionStateView@th105@@QAEXHMMEH@Z',
        '?emit_effect@AliceObjectUpdateView@th105@@QAEXHMMEH@Z',
        '?emit_effect@MarisaObjectUpdateView@th105@@QAEXHMMEH@Z',
        '?emit_effect@MarisaSpawnOwnerView@th105@@QAEXHMMEH@Z',
        '?emit_effect@PatchouliActionEntryView@th105@@QAEXFMMEH@Z',
        '?emit_effect@ReimuFinalizationView@th105@@QAEXHMMEH@Z',
        '?emit_effect@SuikaObjectUpdateView@th105@@QAEXHMMEH@Z',
        '?emit_effect@UdongeActionEntryView@th105@@QAEXHMMEH@Z',
        '?emit_effect@UdongeObjectUpdateView@th105@@QAEXHMMEH@Z',
        '?emit_effect@YukariActionEntryView@th105@@QAEXFMMEH@Z',
        '?emit_fighter_effect@ReimuActionStatePreludeView@th105@@QAEXHMMEH@Z',
        '?emit_fighter_effect@YoumuObjectUpdateView@th105@@QAEXHMMEH@Z',
        '?emit_fighter_effect_433cc0@AliceFighterActionStateView@th105@@QAEXHMMEH@Z',
        '?emit_fighter_effect_433cc0@AyaFighterEffectCallView@th105@@QAEXHMMEH@Z',
        '?emit_fighter_effect_433cc0@IkuActionStateView@th105@@QAEXHMMEH@Z',
        '?emit_fighter_effect_433cc0@YoumuActionStateView@th105@@QAEXHMMEH@Z',
    )),
    *((view, '?spawn_unparented_related_object@CharacterObjectEffectEmitter@th105@@QAEPAXHMMHHPBIH@Z') for view in (  # 0x0064CCB0
        '?spawn_unparented@AliceObjectEntryView@th105@@QAEPAXHMMEHPBIH@Z',
        '?spawn_unparented@AliceObjectUpdateView@th105@@QAEPAXHMMCCPBXH@Z',
        '?spawn_unparented@IkuObjectEntryView@th105@@QAEPAXHMMEHPBIH@Z',
        '?spawn_unparented@IkuObjectUpdateView@th105@@QAEPAXHMMEHPBIH@Z',
        '?spawn_unparented@KomachiObjectEntryView@th105@@QAEPAXHMMEHPBIH@Z',
        '?spawn_unparented@KomachiObjectUpdateView@th105@@QAEPAXHMMEHPBIH@Z',
        '?spawn_unparented@MarisaObjectEntryView@th105@@QAEPAXHMMEHPBIH@Z',
        '?spawn_unparented@MarisaObjectUpdateView@th105@@QAEPAXHMMEHPBXH@Z',
        '?spawn_unparented@PatchouliObjectEntryView@th105@@QAEPAXHMMEHPBIH@Z',
        '?spawn_unparented@PatchouliObjectUpdateView@th105@@QAEPAXHMMCCPBXH@Z',
        '?spawn_unparented@RemiliaObjectUpdateView@th105@@QAEPAXHMMEHPBIH@Z',
        '?spawn_unparented@SakuyaObjectUpdateView@th105@@QAEPAXHMMHHPBIH@Z',
        '?spawn_unparented@SuikaObjectEntryView@th105@@QAEPAXHMMEHPBIH@Z',
        '?spawn_unparented@SuikaObjectUpdateView@th105@@QAEPAXHMMCCPBXH@Z',
        '?spawn_unparented@TenshiObjectEntryView@th105@@QAEPAXHMMEHPBIH@Z',
        '?spawn_unparented@TenshiObjectUpdateView@th105@@QAEPAXHMMEHPBIH@Z',
        '?spawn_unparented@UdongeObjectEntryView@th105@@QAEPAXHMMEHPBIH@Z',
        '?spawn_unparented@UdongeObjectUpdateView@th105@@QAEPAXHMMCCPBXH@Z',
        '?spawn_unparented@YoumuObjectUpdateView@th105@@QAEPAXHMMECPBIH@Z',
        '?spawn_unparented@YukariObjectEntryView@th105@@QAEPAXHMMEHPBIH@Z',
        '?spawn_unparented@YukariObjectUpdateView@th105@@QAEPAXHMMEHPBIH@Z',
        '?spawn_unparented@YuyukoObjectEntryView@th105@@QAEPAXHMMEHPBIH@Z',
        '?spawn_unparented@YuyukoObjectUpdateView@th105@@QAEPAXHMMEHPBIH@Z',
        '?spawn_unparented_related_object@AyaObjectSpawnCallView@th105@@QAEPAXHMMCEPBIH@Z',
        '?spawn_unparented_related_object@ReimuObjectActionStateStagingView@th105@@QAEPAXHMMDDPBXH@Z',
    )),
    *((view, '?spawn_parented_related_object@CharacterObjectEffectEmitter@th105@@QAEPAXHMMHHPBIH@Z') for view in (  # 0x004FCA60
        '?spawn_parented@AliceObjectEntryView@th105@@QAEPAXHMMEHPBIH@Z',
        '?spawn_parented@AliceObjectUpdateView@th105@@QAEPAXHMMCCPBXH@Z',
        '?spawn_parented@IkuObjectEntryView@th105@@QAEPAXHMMEHPBIH@Z',
        '?spawn_parented@IkuObjectUpdateView@th105@@QAEPAXHMMEHPBIH@Z',
        '?spawn_parented@MarisaObjectEntryView@th105@@QAEPAXHMMEHPBIH@Z',
        '?spawn_parented@MarisaObjectUpdateView@th105@@QAEPAXHMMEHPBXH@Z',
        '?spawn_parented@PatchouliObjectEntryView@th105@@QAEPAXHMMEHPBIH@Z',
        '?spawn_parented@PatchouliObjectUpdateView@th105@@QAEPAXHMMCCPBXH@Z',
        '?spawn_parented@RemiliaObjectEntryView@th105@@QAEPAXHMMCHPBIH@Z',
        '?spawn_parented@SakuyaObjectUpdateView@th105@@QAEPAXHMMHHPBIH@Z',
        '?spawn_parented@SuikaObjectUpdateView@th105@@QAEPAXHMMCCPBXH@Z',
        '?spawn_parented@TenshiObjectEntryView@th105@@QAEPAXHMMEHPBIH@Z',
        '?spawn_parented@TenshiObjectUpdateView@th105@@QAEPAXHMMEHPBIH@Z',
        '?spawn_parented@UdongeObjectEntryView@th105@@QAEPAXHMMEHPBIH@Z',
        '?spawn_parented@UdongeObjectUpdateView@th105@@QAEPAXHMMCCPBXH@Z',
        '?spawn_parented@YukariObjectEntryView@th105@@QAEPAXHMMEHPBIH@Z',
        '?spawn_parented@YukariObjectUpdateView@th105@@QAEPAXHMMEHPBIH@Z',
        '?spawn_parented@YuyukoObjectEntryView@th105@@QAEPAXHMMEHPBIH@Z',
        '?spawn_parented@YuyukoObjectUpdateView@th105@@QAEPAXHMMEHPBIH@Z',
    )),
    *((view, '?advance_secondary_event_effect_cycle@Fighter@th105@@QAEXXZ') for view in (  # 0x00473F90
        '?advance_secondary_event_effect_cycle@AliceFighterActionStateView@th105@@QAEXXZ',
        '?advance_secondary_event_effect_cycle@IkuActionStateView@th105@@QAEXXZ',
        '?advance_secondary_event_effect_cycle@ReimuActionStatePreludeView@th105@@QAEXXZ',
        '?advance_secondary_event_effect_cycle@ReimuFinalizationView@th105@@QAEXXZ',
        '?advance_secondary_event_effect_cycle@UdongeActionEntryView@th105@@QAEXXZ',
        '?advance_secondary_event_effect_cycle@YoumuActionStateView@th105@@QAEXXZ',
        '?advance_secondary_event_effect_cycle@YukariActionEntryView@th105@@QAEXXZ',
        '?secondary_cycle@AyaActionStateView@th105@@QAEXXZ',
        '?secondary_cycle@KomachiActionStateView@th105@@QAEXXZ',
        '?secondary_cycle@MarisaActionStateView@th105@@QAEXXZ',
        '?secondary_cycle@PatchouliActionStateView@th105@@QAEXXZ',
        '?secondary_cycle@RemiliaActionStateView@th105@@QAEXXZ',
        '?secondary_cycle@SakuyaActionStateView@th105@@QAEXXZ',
        '?secondary_cycle@SuikaActionStateView@th105@@QAEXXZ',
        '?secondary_cycle@TenshiActionStateView@th105@@QAEXXZ',
        '?secondary_cycle@UdongeActionStateView@th105@@QAEXXZ',
        '?secondary_cycle@YukariActionStateView@th105@@QAEXXZ',
        '?secondary_cycle@YuyukoActionStateView@th105@@QAEXXZ',
    )),
    *((view, '?dispatch_indexed_sequence_window@Fighter@th105@@QAEXCHH@Z') for view in (  # 0x0045DEB0
        '?dispatch_indexed_sequence_window@AliceFighterActionStateView@th105@@QAEXCHH@Z',
        '?dispatch_indexed_sequence_window@IkuActionStateView@th105@@QAEXCHH@Z',
        '?dispatch_indexed_sequence_window@ReimuActionStatePreludeView@th105@@QAEXCHH@Z',
        '?dispatch_indexed_sequence_window@YoumuActionStateView@th105@@QAEXCHH@Z',
        '?dispatch_sequence_window@PatchouliActionEntryView@th105@@QAEXCHH@Z',
        '?dispatch_sequence_window@ReimuFinalizationView@th105@@QAEXCHH@Z',
        '?sequence_window@AyaActionStateView@th105@@QAEXCHH@Z',
        '?sequence_window@KomachiActionStateView@th105@@QAEXCHH@Z',
        '?sequence_window@MarisaActionStateView@th105@@QAEXCHH@Z',
        '?sequence_window@PatchouliActionStateView@th105@@QAEXCHH@Z',
        '?sequence_window@RemiliaActionStateView@th105@@QAEXCHH@Z',
        '?sequence_window@SakuyaActionStateView@th105@@QAEXCHH@Z',
        '?sequence_window@SuikaActionStateView@th105@@QAEXCHH@Z',
        '?sequence_window@TenshiActionStateView@th105@@QAEXCHH@Z',
        '?sequence_window@UdongeActionStateView@th105@@QAEXCHH@Z',
        '?sequence_window@YukariActionStateView@th105@@QAEXCHH@Z',
        '?sequence_window@YuyukoActionStateView@th105@@QAEXCHH@Z',
    )),
    ('?initialize_fighter_phase_631e0@th105@@YIHPAVRemiliaActionStateView@1@@Z',
     '?initialize_fighter_phase_631e0@th105@@YIXPAUFighter@1@@Z'),  # 0x00464200
    *((view, '?replace_secondary_animation@CharacterObjectEffectEmitter@th105@@QAEXHMHHH@Z') for view in (  # 0x00496420
        '?replace_secondary@IkuObjectEntryView@th105@@QAEXHMHHH@Z',
        '?replace_secondary@KomachiObjectEntryView@th105@@QAEXHMHHH@Z',
        '?replace_secondary@MarisaObjectEntryView@th105@@QAEXFMHHH@Z',
        '?replace_secondary@MarisaObjectUpdateView@th105@@QAEXHMHHH@Z',
        '?replace_secondary@PatchouliObjectEntryView@th105@@QAEXFMHHH@Z',
        '?replace_secondary@PatchouliObjectUpdateView@th105@@QAEXHMHHH@Z',
        '?replace_secondary@RemiliaObjectEntryView@th105@@QAEXHMHHH@Z',
        '?replace_secondary@RemiliaObjectUpdateView@th105@@QAEXFMHHH@Z',
        '?replace_secondary@SakuyaObjectUpdateView@th105@@QAEXHMHHH@Z',
        '?replace_secondary@SuikaObjectUpdateView@th105@@QAEXHMHHH@Z',
        '?replace_secondary@UdongeObjectUpdateView@th105@@QAEXHMHHH@Z',
        '?replace_secondary@YukariObjectUpdateView@th105@@QAEXHMHHH@Z',
        '?replace_secondary@YuyukoObjectEntryView@th105@@QAEXFMHHH@Z',
        '?replace_secondary@YuyukoObjectUpdateView@th105@@QAEXHMHHH@Z',
        '?replace_secondary_animation@ReimuObjectActionStateStagingView@th105@@QAEXFMHHH@Z',
    )),
    *((view, '?initialize_common_action_entry@CommonActionEntryView@th105@@QAEXXZ') for view in (  # 0x00477830
        '?initialize_common_action_entry@AyaActionEntryView@th105@@QAEXXZ',
        '?initialize_common_action_entry@IkuActionEntryView@th105@@QAEXXZ',
        '?initialize_common_action_entry@KomachiActionEntryView@th105@@QAEXXZ',
        '?initialize_common_action_entry@MarisaActionEntryView@th105@@QAEXXZ',
        '?initialize_common_action_entry@PatchouliActionEntryView@th105@@QAEXXZ',
        '?initialize_common_action_entry@ReimuFinalizationView@th105@@QAEXXZ',
        '?initialize_common_action_entry@RemiliaActionEntryView@th105@@QAEXXZ',
        '?initialize_common_action_entry@SakuyaActionEntryView@th105@@QAEXXZ',
        '?initialize_common_action_entry@SuikaActionEntryView@th105@@QAEXXZ',
        '?initialize_common_action_entry@TenshiActionEntryView@th105@@QAEXXZ',
        '?initialize_common_action_entry@YoumuFighterActionEntryView@th105@@QAEXXZ',
        '?initialize_common_action_entry@YukariActionEntryView@th105@@QAEXXZ',
        '?initialize_common_action_entry@YuyukoActionEntryView@th105@@QAEXXZ',
        '?initialize_common_action_state@AliceActionEntryView@th105@@QAEXXZ',
        '?initialize_common_action_state@UdongeActionEntryView@th105@@QAEXXZ',
    )),
    *((view, '?is_y_at_or_below_stage_surface@th105@@YIHPAUFighter@1@@Z') for view in (  # 0x00435DC0
        '?aya_is_y_at_or_below_stage_surface@th105@@YIHPAVAyaObjectActionView@1@@Z',
        '?aya_on_surface@th105@@YIHPAVAyaActionStateView@1@@Z',
        '?is_y_at_or_below_stage_surface@th105@@YIHPAVIkuActionStateView@1@@Z',
        '?is_y_at_or_below_stage_surface@th105@@YIHPAX@Z',
        '?komachi_on_surface@th105@@YIEPAVKomachiActionStateView@1@@Z',
        '?marisa_on_surface@th105@@YIEPAVMarisaActionStateView@1@@Z',
        '?patchouli_on_surface@th105@@YIHPAVPatchouliActionStateView@1@@Z',
        '?remilia_on_surface@th105@@YIEPAVRemiliaActionStateView@1@@Z',
        '?sakuya_on_surface@th105@@YIHPAVSakuyaActionStateView@1@@Z',
        '?suika_on_surface@th105@@YIEPAVSuikaActionStateView@1@@Z',
        '?tenshi_on_surface@th105@@YIHPAVTenshiActionStateView@1@@Z',
        '?udonge_on_surface@th105@@YIEPAVUdongeActionStateView@1@@Z',
        '?yukari_on_surface@th105@@YIEPAVYukariActionStateView@1@@Z',
        '?yuyuko_on_surface@th105@@YIHPAVYuyukoActionStateView@1@@Z',
    )),
    *((view, '?update_common_action_state@CharacterExActionStateView@th105@@QAEXXZ') for view in (  # 0x004740C0
        '?common_update@AyaActionStateView@th105@@QAEXXZ',
        '?common_update@KomachiActionStateView@th105@@QAEXXZ',
        '?common_update@MarisaActionStateView@th105@@QAEXXZ',
        '?common_update@PatchouliActionStateView@th105@@QAEXXZ',
        '?common_update@RemiliaActionStateView@th105@@QAEXXZ',
        '?common_update@SakuyaActionStateView@th105@@QAEXXZ',
        '?common_update@SuikaActionStateView@th105@@QAEXXZ',
        '?common_update@TenshiActionStateView@th105@@QAEXXZ',
        '?common_update@UdongeActionStateView@th105@@QAEXXZ',
        '?common_update@YukariActionStateView@th105@@QAEXXZ',
        '?common_update@YuyukoActionStateView@th105@@QAEXXZ',
        '?update_common_action_state@AliceFighterActionStateView@th105@@QAEXXZ',
        '?update_common_action_state@IkuActionStateView@th105@@QAEXXZ',
        '?update_common_action_state@ReimuActionStatePreludeView@th105@@QAEXXZ',
        '?update_common_action_state@YoumuActionStateView@th105@@QAEXXZ',
    )),
    *((view, '?charge_card_gauge@FighterScaledCounterView@th105@@QAEHH@Z') for view in (  # 0x00478DF0
        '?charge_card_gauge@AliceFighterActionStateView@th105@@QAEHH@Z',
        '?charge_card_gauge@IkuActionStateView@th105@@QAEHH@Z',
        '?charge_card_gauge@YoumuActionStateView@th105@@QAEHH@Z',
        '?charge_card_gauge@ReimuActionStatePreludeView@th105@@QAEHH@Z',
        '?charge_card_gauge@AyaActionStateView@th105@@QAEHH@Z',
        '?charge_card_gauge@KomachiActionStateView@th105@@QAEHH@Z',
        '?charge_card_gauge@MarisaActionStateView@th105@@QAEHH@Z',
        '?charge_card_gauge@PatchouliActionStateView@th105@@QAEHH@Z',
        '?charge_card_gauge@RemiliaActionStateView@th105@@QAEHH@Z',
        '?charge_card_gauge@SakuyaActionStateView@th105@@QAEHH@Z',
        '?charge_card_gauge@SuikaActionStateView@th105@@QAEHH@Z',
        '?charge_card_gauge@TenshiActionStateView@th105@@QAEHH@Z',
        '?charge_card_gauge@UdongeActionStateView@th105@@QAEHH@Z',
        '?charge_card_gauge@YukariActionStateView@th105@@QAEHH@Z',
        '?charge_card_gauge@YuyukoActionStateView@th105@@QAEHH@Z',
    )),
    *((view, '?consume_spirit@Fighter@th105@@QAEXFH@Z') for view in (  # 0x0046BF30
        '?consume_spirit@AliceFighterActionStateView@th105@@QAEXFH@Z',
        '?consume_spirit@IkuActionStateView@th105@@QAEXFH@Z',
        '?consume_spirit@ReimuActionStatePreludeView@th105@@QAEXFH@Z',
        '?consume_spirit@YoumuActionStateView@th105@@QAEXFH@Z',
        '?counter@AyaActionStateView@th105@@QAEXFH@Z',
        '?counter@KomachiActionStateView@th105@@QAEXFH@Z',
        '?counter@MarisaActionStateView@th105@@QAEXFH@Z',
        '?counter@PatchouliActionStateView@th105@@QAEXFH@Z',
        '?counter@RemiliaActionStateView@th105@@QAEXFH@Z',
        '?counter@SakuyaActionStateView@th105@@QAEXFH@Z',
        '?counter@SuikaActionStateView@th105@@QAEXFH@Z',
        '?counter@TenshiActionStateView@th105@@QAEXFH@Z',
        '?counter@UdongeActionStateView@th105@@QAEXFH@Z',
        '?counter@YukariActionStateView@th105@@QAEXFH@Z',
        '?counter@YuyukoActionStateView@th105@@QAEXFH@Z',
    )),
    *((view, '?try_dispatch_directional_action_208_210@FighterDirectionalActionGateView@th105@@QAEEH@Z') for view in (  # 0x00478EE0
        '?directional@AyaActionStateView@th105@@QAEEH@Z',
        '?directional@KomachiActionStateView@th105@@QAEEH@Z',
        '?directional@MarisaActionStateView@th105@@QAEEH@Z',
        '?directional@PatchouliActionStateView@th105@@QAEEH@Z',
        '?directional@RemiliaActionStateView@th105@@QAEEH@Z',
        '?directional@SakuyaActionStateView@th105@@QAEEH@Z',
        '?directional@SuikaActionStateView@th105@@QAEEH@Z',
        '?directional@TenshiActionStateView@th105@@QAEEH@Z',
        '?directional@UdongeActionStateView@th105@@QAEEH@Z',
        '?directional@YukariActionStateView@th105@@QAEEH@Z',
        '?directional@YuyukoActionStateView@th105@@QAEEH@Z',
        '?try_dispatch_directional_action_208_210@AliceFighterActionStateView@th105@@QAEEH@Z',
        '?try_dispatch_directional_action_208_210@IkuActionStateView@th105@@QAEEH@Z',
        '?try_dispatch_directional_action_208_210@ReimuActionStatePreludeView@th105@@QAEEH@Z',
        '?try_dispatch_directional_action_208_210@YoumuActionStateView@th105@@QAEEH@Z',
    )),
    *((view, '?resolve_stage_surface_landing_transition@FighterLandingTransitionView@th105@@QAEEXZ') for view in (  # 0x00473DD0
        '?landing@AyaActionStateView@th105@@QAEEXZ',
        '?landing@KomachiActionStateView@th105@@QAEEXZ',
        '?landing@MarisaActionStateView@th105@@QAEEXZ',
        '?landing@PatchouliActionStateView@th105@@QAEEXZ',
        '?landing@RemiliaActionStateView@th105@@QAEEXZ',
        '?landing@SakuyaActionStateView@th105@@QAEEXZ',
        '?landing@SuikaActionStateView@th105@@QAEEXZ',
        '?landing@TenshiActionStateView@th105@@QAEEXZ',
        '?landing@UdongeActionStateView@th105@@QAEEXZ',
        '?landing@YukariActionStateView@th105@@QAEEXZ',
        '?landing@YuyukoActionStateView@th105@@QAEEXZ',
        '?resolve_stage_surface_landing_transition@AliceFighterActionStateView@th105@@QAEEXZ',
        '?resolve_stage_surface_landing_transition@IkuActionStateView@th105@@QAEEXZ',
        '?resolve_stage_surface_landing_transition@ReimuActionStatePreludeView@th105@@QAEEXZ',
        '?resolve_stage_surface_landing_transition@YoumuActionStateView@th105@@QAEEXZ',
    )),
    *((view, '?continue_action_980@ObjectAction980View@th105@@QAEXXZ') for view in (  # 0x00596370
        '?continue_action_980@AliceObjectEntryView@th105@@QAEXXZ',
        '?continue_action_980@IkuObjectEntryView@th105@@QAEXXZ',
        '?continue_action_980@KomachiObjectEntryView@th105@@QAEXXZ',
        '?continue_action_980@MarisaObjectEntryView@th105@@QAEXXZ',
        '?continue_action_980@PatchouliObjectEntryView@th105@@QAEXXZ',
        '?continue_action_980@RemiliaObjectEntryView@th105@@QAEXXZ',
        '?continue_action_980@SakuyaObjectEntryView@th105@@QAEXXZ',
        '?continue_action_980@SuikaObjectEntryView@th105@@QAEXXZ',
        '?continue_action_980@TenshiObjectEntryView@th105@@QAEXXZ',
        '?continue_action_980@UdongeObjectEntryView@th105@@QAEXXZ',
        '?continue_action_980@YukariObjectEntryView@th105@@QAEXXZ',
        '?continue_action_980@YuyukoObjectEntryView@th105@@QAEXXZ',
        '?continue_action_980_596370@AyaObjectActionView@th105@@QAEXXZ',
        '?continue_action_980_596370@ReimuObjectActionEntryView@th105@@QAEXXZ',
        '?continue_action_980_596370@YoumuObjectActionEntryView@th105@@QAEXXZ',
    )),
    *((view, '?update_ping_pong_motion_and_periodic_spawn@CharacterObjectEffectEmitter@th105@@QAEXXZ') for view in (  # 0x0053CBC0
        '?update_ping_pong_motion@AliceObjectUpdateView@th105@@QAEXXZ',
        '?update_ping_pong_motion@IkuObjectUpdateView@th105@@QAEXXZ',
        '?update_ping_pong_motion@KomachiObjectUpdateView@th105@@QAEXXZ',
        '?update_ping_pong_motion@MarisaObjectUpdateView@th105@@QAEXXZ',
        '?update_ping_pong_motion@PatchouliObjectUpdateView@th105@@QAEXXZ',
        '?update_ping_pong_motion@RemiliaObjectUpdateView@th105@@QAEXXZ',
        '?update_ping_pong_motion@SakuyaObjectUpdateView@th105@@QAEXXZ',
        '?update_ping_pong_motion@SuikaObjectUpdateView@th105@@QAEXXZ',
        '?update_ping_pong_motion@TenshiObjectUpdateView@th105@@QAEXXZ',
        '?update_ping_pong_motion@UdongeObjectUpdateView@th105@@QAEXXZ',
        '?update_ping_pong_motion@YoumuObjectUpdateView@th105@@QAEXXZ',
        '?update_ping_pong_motion@YukariObjectUpdateView@th105@@QAEXXZ',
        '?update_ping_pong_motion@YuyukoObjectUpdateView@th105@@QAEXXZ',
    )),
    *((view, '?turn_heading_toward_related@CharacterObjectEffectEmitter@th105@@QAEXMMM@Z') for view in (  # 0x004E0BF0
        '?turn_heading@AliceObjectUpdateView@th105@@QAEXMMM@Z',
        '?turn_heading@IkuObjectUpdateView@th105@@QAEXMMM@Z',
        '?turn_heading@KomachiObjectUpdateView@th105@@QAEXMMM@Z',
        '?turn_heading@MarisaObjectUpdateView@th105@@QAEXMMM@Z',
        '?turn_heading@PatchouliObjectUpdateView@th105@@QAEXMMM@Z',
        '?turn_heading@RemiliaObjectUpdateView@th105@@QAEXMMM@Z',
        '?turn_heading@SakuyaObjectUpdateView@th105@@QAEXMMM@Z',
        '?turn_heading@SuikaObjectUpdateView@th105@@QAEXMMM@Z',
        '?turn_heading@TenshiObjectUpdateView@th105@@QAEXMMM@Z',
        '?turn_heading@UdongeObjectUpdateView@th105@@QAEXMMM@Z',
        '?turn_heading@YoumuObjectUpdateView@th105@@QAEXMMM@Z',
        '?turn_heading@YukariObjectUpdateView@th105@@QAEXMMM@Z',
        '?turn_heading@YuyukoObjectUpdateView@th105@@QAEXMMM@Z',
    )),
    *((view, '?emit_repeated_effects_for_owner_state@CharacterObjectEffectEmitter@th105@@QAEEHHH@Z') for view in (  # 0x005575C0
        '?emit_repeated@AliceObjectUpdateView@th105@@QAEEHHH@Z',
        '?emit_repeated@IkuObjectUpdateView@th105@@QAEEHHH@Z',
        '?emit_repeated@KomachiObjectUpdateView@th105@@QAEEHHH@Z',
        '?emit_repeated@MarisaObjectUpdateView@th105@@QAEEHHH@Z',
        '?emit_repeated@PatchouliObjectUpdateView@th105@@QAEEHHH@Z',
        '?emit_repeated@RemiliaObjectUpdateView@th105@@QAEEHHH@Z',
        '?emit_repeated@SakuyaObjectUpdateView@th105@@QAEEHHH@Z',
        '?emit_repeated@SuikaObjectUpdateView@th105@@QAEEHHH@Z',
        '?emit_repeated@TenshiObjectUpdateView@th105@@QAEEHHH@Z',
        '?emit_repeated@UdongeObjectUpdateView@th105@@QAEEHHH@Z',
        '?emit_repeated@YoumuObjectUpdateView@th105@@QAEEHHH@Z',
        '?emit_repeated@YukariObjectUpdateView@th105@@QAEEHHH@Z',
        '?emit_repeated@YuyukoObjectUpdateView@th105@@QAEEHHH@Z',
    )),
    *((view, '?set_shared_second_target@SharedEventStateForwarder@th105@@QAEDDM@Z') for view in (  # 0x00476AD0
        '?set_shared_second_target@AliceEventView@th105@@QAEDDM@Z',
        '?set_shared_second_target@AyaEventView@th105@@QAEDDM@Z',
        '?set_shared_second_target@IkuActionStateView@th105@@QAECCM@Z',
        '?set_shared_second_target@IkuEventView@th105@@QAEDDM@Z',
        '?set_shared_second_target@KomachiEventView@th105@@QAEDDM@Z',
        '?set_shared_second_target@ReimuEventView@th105@@QAEDDM@Z',
        '?set_shared_second_target@RemiliaEventView@th105@@QAEDDM@Z',
        '?set_shared_second_target@SuikaEventView@th105@@QAEDDM@Z',
        '?set_shared_second_target@TenshiEventView@th105@@QAEDDM@Z',
        '?set_shared_second_target@YukariEventView@th105@@QAEDDM@Z',
        '?shared_second@AyaActionStateView@th105@@QAECCM@Z',
        '?shared_second@SuikaActionStateView@th105@@QAECCM@Z',
        '?shared_second@TenshiActionStateView@th105@@QAECCM@Z',
    )),
    *((view, '?advance_phase_counter_conditional@CharacterObjectRuntime@th105@@QAEEH@Z') for view in (  # 0x0064CD00
        '?advance_phase@AliceObjectUpdateView@th105@@QAEEH@Z',
        '?advance_phase@IkuObjectUpdateView@th105@@QAEEH@Z',
        '?advance_phase@KomachiObjectUpdateView@th105@@QAEEH@Z',
        '?advance_phase@MarisaObjectUpdateView@th105@@QAEEH@Z',
        '?advance_phase@PatchouliObjectUpdateView@th105@@QAEEH@Z',
        '?advance_phase@RemiliaObjectUpdateView@th105@@QAEEH@Z',
        '?advance_phase@SuikaObjectUpdateView@th105@@QAEEH@Z',
        '?advance_phase@TenshiObjectUpdateView@th105@@QAEEH@Z',
        '?advance_phase@UdongeObjectUpdateView@th105@@QAEEH@Z',
        '?advance_phase@YoumuObjectUpdateView@th105@@QAEEH@Z',
        '?advance_phase@YukariObjectUpdateView@th105@@QAEEH@Z',
        '?advance_phase@YuyukoObjectUpdateView@th105@@QAEEH@Z',
        '?advance_phase_counter_conditional@AyaObjectActionView@th105@@QAEEH@Z',
    )),
    *((view, '?atan2_degrees@th105@@YAMMM@Z') for view in (  # 0x00406540
        '?aya_atan@th105@@YAMMM@Z',
        '?komachi_atan@th105@@YAMMM@Z',
        '?marisa_atan@th105@@YAMMM@Z',
        '?patchouli_atan@th105@@YAMMM@Z',
        '?remilia_atan@th105@@YAMMM@Z',
        '?sakuya_atan@th105@@YAMMM@Z',
        '?suika_atan@th105@@YAMMM@Z',
        '?tenshi_atan@th105@@YAMMM@Z',
        '?udonge_atan@th105@@YAMMM@Z',
        '?yukari_atan@th105@@YAMMM@Z',
        '?yuyuko_atan@th105@@YAMMM@Z',
    )),
    *((view, '?advance_state_six_counter_conditional@CharacterObjectRuntime@th105@@QAEEH@Z') for view in (  # 0x004963A0
        '?advance_six@AliceObjectUpdateView@th105@@QAEEH@Z',
        '?advance_six@IkuObjectUpdateView@th105@@QAEEH@Z',
        '?advance_six@KomachiObjectUpdateView@th105@@QAEEH@Z',
        '?advance_six@MarisaObjectUpdateView@th105@@QAEEH@Z',
        '?advance_six@PatchouliObjectUpdateView@th105@@QAEEH@Z',
        '?advance_six@SuikaObjectUpdateView@th105@@QAEEH@Z',
        '?advance_six@TenshiObjectUpdateView@th105@@QAEEH@Z',
        '?advance_six@UdongeObjectUpdateView@th105@@QAEEH@Z',
        '?advance_six@YoumuObjectUpdateView@th105@@QAEEH@Z',
        '?advance_six@YukariObjectUpdateView@th105@@QAEEH@Z',
        '?advance_six@YuyukoObjectUpdateView@th105@@QAEEH@Z',
    )),
    *((view, '?mt19937_next_u32@th105@@YAIXZ') for view in (  # 0x004066B0
        '?aya_random_u32@th105@@YAIXZ',
        '?komachi_random_u32@th105@@YAIXZ',
        '?marisa_random_u32@th105@@YAIXZ',
        '?patchouli_random_u32@th105@@YAIXZ',
        '?remilia_random_u32@th105@@YAIXZ',
        '?sakuya_random_u32@th105@@YAIXZ',
        '?suika_random_u32@th105@@YAIXZ',
        '?tenshi_random_u32@th105@@YAIXZ',
        '?udonge_random_u32@th105@@YAIXZ',
        '?yukari_random_u32@th105@@YAIXZ',
        '?yuyuko_random_u32@th105@@YAIXZ',
    )),
    *((view, '?lookup_orientation_cosine_quantized_abs@th105@@YAMM@Z') for view in (  # 0x004063D0
        '?aya_cosine@th105@@YAMM@Z',
        '?komachi_cosine@th105@@YAMM@Z',
        '?marisa_cosine@th105@@YAMM@Z',
        '?patchouli_cosine@th105@@YAMM@Z',
        '?remilia_cosine@th105@@YAMM@Z',
        '?sakuya_cosine@th105@@YAMM@Z',
        '?suika_cosine@th105@@YAMM@Z',
        '?tenshi_cosine@th105@@YAMM@Z',
        '?udonge_cosine@th105@@YAMM@Z',
        '?yukari_cosine@th105@@YAMM@Z',
        '?yuyuko_cosine@th105@@YAMM@Z',
    )),
    *((view, '?lookup_orientation_sine_quantized_abs@th105@@YAMM@Z') for view in (  # 0x00406360
        '?aya_sine@th105@@YAMM@Z',
        '?komachi_sine@th105@@YAMM@Z',
        '?marisa_sine@th105@@YAMM@Z',
        '?patchouli_sine@th105@@YAMM@Z',
        '?remilia_sine@th105@@YAMM@Z',
        '?sakuya_sine@th105@@YAMM@Z',
        '?suika_sine@th105@@YAMM@Z',
        '?tenshi_sine@th105@@YAMM@Z',
        '?udonge_sine@th105@@YAMM@Z',
        '?yukari_sine@th105@@YAMM@Z',
        '?yuyuko_sine@th105@@YAMM@Z',
    )),
    *((view, '?selector_random_roll@th105@@YAHH@Z') for view in (  # 0x004067D0
        '?aya_random@th105@@YAHH@Z',
        '?komachi_random@th105@@YAIH@Z',
        '?marisa_random@th105@@YAIH@Z',
        '?patchouli_random@th105@@YAIH@Z',
        '?remilia_random@th105@@YAIH@Z',
        '?sakuya_random@th105@@YAHH@Z',
        '?suika_random@th105@@YAIH@Z',
        '?tenshi_random@th105@@YAIH@Z',
        '?udonge_random@th105@@YAIH@Z',
        '?yukari_random@th105@@YAIH@Z',
        '?yuyuko_random@th105@@YAIH@Z',
    )),
    *((view, '?position_relative_to_owner_offsets@CharacterObjectEffectEmitter@th105@@QAEPAUFighter@2@HH@Z') for view in (  # 0x005B0400
        '?position_relative@IkuObjectUpdateView@th105@@QAEPAXHH@Z',
        '?position_relative@RemiliaObjectUpdateView@th105@@QAEPAXHH@Z',
        '?position_relative@TenshiObjectUpdateView@th105@@QAEPAXHH@Z',
        '?position_relative@YoumuObjectUpdateView@th105@@QAEPAXHH@Z',
        '?position_relative@YukariObjectUpdateView@th105@@QAEPAXHH@Z',
        '?position_relative@YuyukoObjectUpdateView@th105@@QAEPAXHH@Z',
        '?position_relative_to_owner@MarisaObjectUpdateView@th105@@QAEPAVFighter@2@HH@Z',
        '?position_relative_to_owner@PatchouliObjectUpdateView@th105@@QAEPAUPatchouliUpdateFighterView@2@HH@Z',
        '?position_relative_to_owner@SuikaObjectUpdateView@th105@@QAEPAUSuikaUpdateOwnerView@2@HH@Z',
        '?position_relative_to_owner@UdongeObjectUpdateView@th105@@QAEPAVUdongeUpdateOwnerView@2@HH@Z',
    )),
    *((view, '?publish_bounds_descriptor@CharacterObjectBoundsView@th105@@QAEXHHHHFFF@Z') for view in (  # 0x004FC710
        '?publish_bounds@IkuObjectUpdateView@th105@@QAEXHHHHFFF@Z',
        '?publish_bounds@YuyukoObjectUpdateView@th105@@QAEXHHHHFFF@Z',
        '?publish_bounds_descriptor@AliceObjectUpdateView@th105@@QAEXHHHHFFF@Z',
        '?publish_bounds_descriptor@PatchouliObjectUpdateView@th105@@QAEXHHHHFFF@Z',
        '?publish_bounds_descriptor@SuikaObjectUpdateView@th105@@QAEXHHHHFFF@Z',
        '?publish_bounds_descriptor@UdongeObjectUpdateView@th105@@QAEXHHHHFFF@Z',
        '?publish_bounds_descriptor@YoumuObjectUpdateView@th105@@QAEXHHHHFFF@Z',
    )),
    *((view, '?classify_fighter_x_boundary@Fighter@th105@@QAECXZ') for view in (  # 0x00435910
        '?classify_fighter_x_boundary@MarisaActionStateView@th105@@QAECXZ',
        '?classify_fighter_x_boundary@ReimuActionStatePreludeView@th105@@QAECXZ',
        '?classify_fighter_x_boundary@RemiliaActionStateView@th105@@QAECXZ',
        '?classify_fighter_x_boundary@SuikaActionStateView@th105@@QAECXZ',
        '?classify_fighter_x_boundary@YukariActionStateView@th105@@QAECXZ',
        '?x_boundary@AyaActionStateView@th105@@QAECXZ',
    )),
    *((view, '?set_secondary_animation_alpha@CharacterObjectEffectEmitter@th105@@QAEXE@Z') for view in (  # 0x00496370
        '?set_secondary_alpha@IkuObjectUpdateView@th105@@QAEXE@Z',
        '?set_secondary_alpha@MarisaObjectUpdateView@th105@@QAEXE@Z',
        '?set_secondary_alpha@SakuyaObjectUpdateView@th105@@QAEXE@Z',
        '?set_secondary_alpha@YukariObjectUpdateView@th105@@QAEXE@Z',
        '?set_secondary_alpha@YuyukoObjectUpdateView@th105@@QAEXE@Z',
    )),
    *((view, '?replace_auxiliary_sprite@AnimationAuxiliarySpriteOwnerView@th105@@QAEXF@Z') for view in (  # 0x0045CD70
        '?replace_auxiliary@MarisaObjectEntryView@th105@@QAEXF@Z',
        '?replace_auxiliary@PatchouliObjectEntryView@th105@@QAEXF@Z',
        '?replace_auxiliary@RemiliaObjectEntryView@th105@@QAEXF@Z',
        '?replace_auxiliary@TenshiObjectEntryView@th105@@QAEXF@Z',
        '?replace_auxiliary@YukariObjectEntryView@th105@@QAEXF@Z',
    )),
    *((view, '?square_float_value@th105@@YAMM@Z') for view in (  # 0x00406580
        '?marisa_square@th105@@YAMM@Z',
        '?patchouli_square@th105@@YAMM@Z',
        '?tenshi_square@th105@@YAMM@Z',
    )),
    *((view, '?absolute_scalar_float@th105@@YAMM@Z') for view in (  # 0x00406330
        '?aya_absolute@th105@@YAMM@Z',
        '?sakuya_absolute@th105@@YAMM@Z',
        '?suika_absolute@th105@@YAMM@Z',
    )),
    *((view, '?set_shared_first_target@SharedEventStateForwarder@th105@@QAEDDM@Z') for view in (  # 0x00476AB0
        '?set_shared_first_target@IkuActionStateView@th105@@QAECCM@Z',
        '?shared_first@AyaActionStateView@th105@@QAECCM@Z',
        '?shared_first@SuikaActionStateView@th105@@QAECCM@Z',
        '?shared_first@TenshiActionStateView@th105@@QAECCM@Z',
    )),
    *((view, '?forward_hit_quantity@AnimationSequenceObjectView@th105@@QAEXHHFC@Z') for view in (  # 0x0045C060
        '?forward_hit_quantity@KomachiActionStateView@th105@@QAEXHHFC@Z',
        '?forward_hit_quantity@SuikaActionStateView@th105@@QAEXHHFC@Z',
        '?forward_hit_quantity@SuikaObjectUpdateView@th105@@QAEXHHFC@Z',
        '?forward_hit_quantity@TenshiActionStateView@th105@@QAEXHHFC@Z',
    )),
    *((view, '?release_auxiliary_renderer@CharacterObjectAuxiliaryRendererSlotView@th105@@QAEXXZ') for view in (  # 0x00520860
        '?release_auxiliary@PatchouliObjectUpdateView@th105@@QAEXXZ',
        '?release_auxiliary@TenshiObjectUpdateView@th105@@QAEXXZ',
        '?release_auxiliary@YukariObjectUpdateView@th105@@QAEXXZ',
        '?release_auxiliary@YukariUpdateOwnerView@th105@@QAEXXZ',
    )),
    *((view, '?release_secondary_animation_renderer@CharacterObjectEffectEmitter@th105@@QAEXXZ') for view in (  # 0x004963F0
        '?release_secondary@PatchouliObjectUpdateView@th105@@QAEXXZ',
        '?release_secondary@SakuyaObjectUpdateView@th105@@QAEXXZ',
        '?release_secondary@YukariObjectUpdateView@th105@@QAEXXZ',
    )),
    *((view, '?selector_random_range@th105@@YGHHH@Z') for view in (  # 0x004351A0
        '?random_range@YukariEntryMotionView@th105@@QAEHHH@Z',
        '?selector_random_range@PatchouliUpdateMotionView@th105@@QAEHHH@Z',
        '?selector_random_range@ReimuRandomReceiverView@th105@@QAEHHH@Z',
    )),
    *((view, '?set_global_pair@BattleEnvironment@th105@@QAEPAXMM@Z') for view in (  # 0x00434E10
        '?pair@TenshiEvent130@th105@@QAEPAXMM@Z',
        '?set_global_pair@IkuEventPairView@th105@@QAEPAXMM@Z',
    )),
    *((view, '?set_sprite_uv_size@AnimationRenderObjectView@th105@@QAEXMM@Z') for view in (  # 0x00435520
        '?set_sprite_uv_size@IkuObjectUpdateView@th105@@QAEXMM@Z',
        '?set_sprite_uv_size@KomachiObjectUpdateView@th105@@QAEXMM@Z',
    )),
    *((view, '?set_pending_gate_48a@Fighter@th105@@QAEXF@Z') for view in (  # 0x004776C0
        '?set_counter_48a@SuikaActionStateView@th105@@QAEXF@Z',
        '?set_word_48a@ReimuActionStatePreludeView@th105@@QAEXF@Z',
    )),
    ('?draw_line@CollisionDebugLineView@th105@@QAEHMMMMI@Z',
     '?draw_line@RenderModeManager@th105@@QAEHMMMMI@Z'),  # 0x00401180
    ('?update_flight_state@AliceObjectUpdateView@th105@@QAEEF@Z',
     '?update_from_owner_and_target@AliceObjectFlightState@th105@@QAEEF@Z'),  # 0x004FC7C0
    ('?update_owner_tracking_and_proximity@AliceObjectUpdateView@th105@@QAEEXZ',
     '?update_owner_tracking_and_proximity@AliceObjectOwnerTrackingView@th105@@QAEEXZ'),  # 0x004FC900
    ('?reset_extended_state@FighterResetBaseView@th105@@QAEHXZ',
     '?reset_sparse@FighterSparseResetView@th105@@QAEHXZ'),  # 0x004776D0
    ('?set_shared_third_target@IkuActionStateView@th105@@QAECCM@Z',
     '?set_shared_third_target@SharedEventStateForwarder@th105@@QAEDDM@Z'),  # 0x00476AF0
    ('?set_secondary_flags@IkuObjectUpdateView@th105@@QAEXEE@Z',
     '?set_secondary_animation_runtime_flags@CharacterObjectEffectEmitter@th105@@QAEXEE@Z'),  # 0x00632C10
    ('?emit_owner_gated_pair@KomachiObjectUpdateView@th105@@QAEEXZ',
     '?emit_owner_gated_object_826_pair@KomachiObjectPairEmitterView@th105@@QAEEXZ'),  # 0x005F9350
    ('?sakuya_state_13c_in_32_95@th105@@YI_NPAVSakuyaActionStateView@1@@Z',
     '?is_state_13c_in_32_95@th105@@YI_NPAUFighter@1@@Z'),  # 0x0045E0E0
    ('?consume_steps@SuikaActionStateView@th105@@QAEXC@Z',
     '?crush_spirit_orbs@Fighter@th105@@QAEXD@Z'),  # 0x0045B260
    ('?suika_sine_int@th105@@YAMH@Z',
     '?lookup_orientation_sine@th105@@YAMH@Z'),  # 0x00406480
    ('?tenshi_bgm_volume@th105@@YAXHH@Z',
     '?set_bgm_volume@th105@@YAXHH@Z'),  # 0x0043B170
    ('?pair_mode@TenshiEvent130@th105@@QAEXHE@Z',
     '?set_weather@PairEmbeddedModeView@th105@@QAEXHE@Z'),  # 0x00435CE0
    ('?music@TenshiEvent130@th105@@QAEXHH@Z',
     '?set_stage_music_433860@BattleAudioSetupView@th105@@QAEXHH@Z'),  # 0x00434DE0
    ('?trigger@TenshiEvent130@th105@@QAEXH@Z',
     '?announce_weather@BattleEnvironment@th105@@QAEXH@Z'),  # 0x00434E90
    ('?tenshi_fade_in@th105@@YAXIH@Z',
     '?start_scene_fade_in@th105@@YAXIH@Z'),  # 0x0043B280
    ('?tenshi_fade_out@th105@@YAXIH@Z',
     '?start_scene_fade_out@th105@@YAXIH@Z'),  # 0x0043B240
    ('?set_shared_scalar@TenshiEventView@th105@@QAEHM@Z',
     '?publish_battle_layout_scalar@FighterLandingTransitionView@th105@@QAEXM@Z'),  # 0x004359D0
    ('?fill_stage_surface_range@TenshiSurfaceView@th105@@QAEXMMM@Z',
     '?fill_stage_surface_range@th105@@YGXMMM@Z'),  # 0x00434EE0
    ('?reset_action_visual_state@UdongeActionEntryView@th105@@QAEHXZ',
     '?reset_action_visual_state@UdongeActionVisualStateView@th105@@QAEHXZ'),  # 0x005D06D0
    ('?udonge_tangent@th105@@YAMM@Z',
     '?lookup_orientation_tangent@th105@@YAMM@Z'),  # 0x00406430
    ('?reduce_card_gauge@UdongeUpdateOwnerView@th105@@QAEXF@Z',
     '?reduce_card_gauge@Fighter@th105@@QAEXF@Z'),  # 0x0045D510
    ('?configure_render_history@YoumuActionStateView@th105@@QAEHHCH@Z',
     '?configure_render_history@FighterRenderHistoryConfigView@th105@@QAEHHCH@Z'),  # 0x0045E920
    ('?apply_owner_record@YoumuObjectUpdateView@th105@@QAEEI@Z',
     '?apply_owner_record@YoumuObjectRecordState@th105@@QAEEI@Z'),  # 0x0053CDF0
    ('?gate58c170@YukariInputPolicyView@th105@@QAEEHH@Z',
     '?try_dispatch_mirrored_gate_actions_200_201@Yukari@th105@@QAEEHH@Z'),  # 0x0058C170
    ('?is_at_stage_surface@ReimuActionStatePreludeView@th105@@QAEEXZ',
     '?is_y_at_or_below_stage_surface@th105@@YIHPAUFighter@1@@Z'),  # 0x00435DC0; AL is 0 or 1
    ('?tenshi_play_bgm@th105@@YAXPBD@Z', '_play_bgm'),  # 0x0043CF80
    ('?set_period@FighterPhaseRenderStateConfigView@th105@@QAECC@Z',
     '?set_period@FighterPhaseRenderState@th105@@QAECC@Z'),  # 0x0045A9C0
    ('?set_color_mask@FighterPhaseRenderStateConfigView@th105@@QAEHH@Z',
     '?set_color_mask@FighterPhaseRenderState@th105@@QAEHH@Z'),  # 0x0045A9D0
    ('?render_main@AnimationRenderObjectView@th105@@UAEXXZ',
     '?render_main@AnimationObject@@UAEXXZ'),  # 0x00435280
    ('?render_secondary@SecondaryAnimationRenderView@th105@@QAEXXZ',
     '?render_secondary@SecondaryAnimationRenderRuntimeView@th105@@QAEXXZ'),  # 0x004302A0
    ('?render_auxiliary@AuxiliarySpriteRenderView@th105@@QAEXXZ',
     '?render_auxiliary@AuxiliarySpriteRuntimeView@th105@@QAEXXZ'),  # 0x00434F30
    ('?dispatch_sequence_window@CommonActionEntryView@th105@@QAEXCHH@Z',
     '?dispatch_indexed_sequence_window@Fighter@th105@@QAEXCHH@Z'),  # 0x0045DEB0
    ('?advance_secondary_event_effect_cycle@CommonActionEntryView@th105@@QAEXXZ',
     '?advance_secondary_event_effect_cycle@Fighter@th105@@QAEXXZ'),  # 0x00473F90
    ('?dispatch_event@CommonActionEntryView@th105@@QAEXI@Z',
     '?dispatch_indexed_event_member@FighterLandingTransitionView@th105@@QAEXI@Z'),  # 0x004359F0
    ('?publish_layout_scalar@CommonActionEntryView@th105@@QAEXM@Z',
     '?publish_battle_layout_scalar@FighterLandingTransitionView@th105@@QAEXM@Z'),  # 0x004359D0
    ('?emit_effect@CommonActionEntryView@th105@@QAEXFMMEH@Z',
     '?emit_fighter_effect_433cc0@Fighter@th105@@QAEXHMMHH@Z'),  # 0x00435240
    ('?zero_motion@CommonActionEntryView@th105@@QAEXXZ',
     '?Fighter_zero_velocity_acceleration@FighterMotionResetView@th105@@QAEXXZ'),  # 0x0045AF40
    ('?copy_action_word_176_to_174@CharacterExActionStateView@th105@@QAEXXZ',
     '?copy_action_word_176_to_174@Fighter@th105@@QAEXXZ'),  # 0x0045B250
    ('?has_crossed_stage_surface_while_descending@CharacterExActionStateView@th105@@QAEHXZ',
     '?has_crossed_stage_surface_while_descending@FighterLandingTransitionView@th105@@QAEHXZ'),  # 0x005F9310
    ('?has_crossed_stage_surface_while_descending@KomachiObjectUpdateView@th105@@QAEEXZ',
     '?has_crossed_stage_surface_while_descending@FighterLandingTransitionView@th105@@QAEHXZ'),  # 0x005F9310; AL is 0 or 1
    ('?zero_velocity_acceleration@CharacterExActionStateView@th105@@QAEXXZ',
     '?Fighter_zero_velocity_acceleration@FighterMotionResetView@th105@@QAEXXZ'),  # 0x0045AF40
    ('?dispatch_indexed_sequence_window@CharacterExActionStateView@th105@@QAEXCHH@Z',
     '?dispatch_indexed_sequence_window@Fighter@th105@@QAEXCHH@Z'),  # 0x0045DEB0
    ('?emit_fighter_effect_433cc0@CharacterExActionStateView@th105@@QAEXHMMHH@Z',
     '?emit_fighter_effect_433cc0@Fighter@th105@@QAEXHMMHH@Z'),  # 0x00435240
    ('?dispatch_indexed_event_member@CharacterExActionStateView@th105@@QAEXI@Z',
     '?dispatch_indexed_event_member@FighterLandingTransitionView@th105@@QAEXI@Z'),  # 0x004359F0
    ('?publish_battle_layout_scalar@CharacterExActionStateView@th105@@QAEXM@Z',
     '?publish_battle_layout_scalar@FighterLandingTransitionView@th105@@QAEXM@Z'),  # 0x004359D0
    ('?classify_fighter_x_boundary@CharacterExActionStateView@th105@@QAECXZ',
     '?classify_fighter_x_boundary@Fighter@th105@@QAECXZ'),  # 0x00435910
    ('?advance_frame_and_dispatch@CharacterExActionStateView@th105@@QAEEXZ',
     '?advance_frame_and_dispatch@CharacterObjectRuntime@th105@@QAEEXZ'),  # 0x004351C0
    ('?resolve_stage_surface_landing_transition@CharacterExActionStateView@th105@@QAEEXZ',
     '?resolve_stage_surface_landing_transition@FighterLandingTransitionView@th105@@QAEEXZ'),  # 0x00473DD0
    ('?stage_surface_height_at_x@th105@@YIMPAVCharacterExActionStateView@1@@Z',
     '?stage_surface_height_at_x@th105@@YIMPAUFighter@1@@Z'),  # 0x00435D60
    ('?reset_for_new_record@YoumuObjectRecordState@th105@@QAEXXZ',
     '?apply_current_frame@AnimationSpriteFrameView@th105@@QAEXXZ'),  # 0x00436760
    ('?g_battle_scene_renderer@th105@@3PAEA',
     '?g_info_manager@th105@@3PAUInfoManager@1@A'),  # 0x006FBCA8
    # Concrete fighter and pooled object slots, followed by each manager's
    # secondary-base preallocation and primary spawn slot. All use ECX
    # unadjusted relative to the corresponding vtable's subobject.
    ('?update_slot_28@Alice@@UAEXXZ',
     '?dispatch_action_state@AliceFighterActionStateView@th105@@QAEXXZ'),  # 0x004E9F50
    ('?finalize_action@Alice@@UAEXXZ',
     '?initialize_action_entry@AliceActionEntryView@th105@@QAEXXZ'),  # 0x004F9850
    ('?initialize_battle_state@Alice@@UAEXXZ',
     '?reset_character_state@AliceRoundResetView@th105@@QAEHXZ'),  # 0x004F9800
    ('?dispatch_input@Alice@@UAEXXZ',
     '?dispatch_input@AliceInputPolicyView@th105@@UAEXXZ'),  # 0x004FACD0
    ('?update_cpu_action_policy@Alice@@UAEXXZ',
     '?update_cpu_action_policy@AliceCpuPolicyView@th105@@QAEXXZ'),  # 0x004F4B80
    ('?update_control_mode@Alice@@UAEXXZ',
     '?update_control_mode@AliceControlModeView@th105@@QAEXXZ'),  # 0x004F8E00
    ('?handle_character_event@Alice@@UAEEH@Z',
     '?handle_event_bridge@AliceEventView@th105@@QAEEH@Z'),  # 0x0050ED00
    ('?update_slot_28@Aya@@UAEXXZ',
     '?dispatch_action_state_vslot28@AyaActionStateView@th105@@QAEXXZ'),  # 0x00602250
    ('?finalize_action@Aya@@UAEXXZ',
     '?initialize_action_entry@AyaActionEntryView@th105@@UAEXXZ'),  # 0x00617000
    ('?initialize_battle_state@Aya@@UAEXXZ',
     '?reset_character_state@RemiliaAyaRoundResetView@th105@@QAEHXZ'),  # 0x00616FE0
    ('?dispatch_input@Aya@@UAEXXZ',
     '?dispatch_input@AyaInputPolicyView@th105@@UAEXXZ'),  # 0x00618660
    ('?update_cpu_action_policy@Aya@@UAEXXZ',
     '?update_cpu_action_policy@AyaCpuActionPolicyView@th105@@QAEXXZ'),  # 0x006126E0
    ('?update_control_mode@Aya@@UAEXXZ',
     '?update_control_mode@AyaControlModeView@th105@@QAEXXZ'),  # 0x00616800
    ('?handle_character_event@Aya@@UAEEH@Z',
     '?handle_event_bridge@AyaEventView@th105@@QAEEH@Z'),  # 0x006203B0
    ('?update_slot_28@Iku@@UAEXXZ',
     '?dispatch_action_state_vslot28@IkuActionStateView@th105@@QAEXXZ'),  # 0x00620920
    ('?finalize_action@Iku@@UAEXXZ',
     '?initialize_action_entry@IkuActionEntryView@th105@@UAEXXZ'),  # 0x0062FFF0
    ('?initialize_battle_state@Iku@@UAEXXZ',
     '?reset_character_state@IkuRoundResetView@th105@@QAEHXZ'),  # 0x0062FFC0
    ('?dispatch_input@Iku@@UAEXXZ',
     '?dispatch_input@IkuInputPolicyView@th105@@UAEXXZ'),  # 0x00631340
    ('?update_cpu_action_policy@Iku@@UAEXXZ',
     '?update_default_cpu_action_policy@CpuActionPolicyView@th105@@QAEXXZ'),  # 0x005F1F80
    ('?update_control_mode@Iku@@UAEXXZ',
     '?update_control_mode@IkuControlModeView@th105@@QAEXXZ'),  # 0x0062F450
    ('?handle_character_event@Iku@@UAEEH@Z',
     '?handle_event_bridge@IkuEventView@th105@@QAEEH@Z'),  # 0x0063CCB0
    ('?update_slot_28@Komachi@@UAEXXZ',
     '?dispatch_action_state_vslot28@KomachiActionStateView@th105@@QAEXXZ'),  # 0x005E20E0
    ('?finalize_action@Komachi@@UAEXXZ',
     '?initialize_action_entry@KomachiActionEntryView@th105@@UAEXXZ'),  # 0x005F6700
    ('?initialize_battle_state@Komachi@@UAEXXZ',
     '?reset_character_state@KomachiRoundResetView@th105@@QAEHXZ'),  # 0x005F66D0
    ('?dispatch_input@Komachi@@UAEXXZ',
     '?dispatch_input@KomachiInputPolicyView@th105@@UAEXXZ'),  # 0x005F7AB0
    ('?update_cpu_action_policy@Komachi@@UAEXXZ',
     '?update_default_cpu_action_policy@CpuActionPolicyView@th105@@QAEXXZ'),  # 0x005F1F80
    ('?update_control_mode@Komachi@@UAEXXZ',
     '?update_control_mode@KomachiControlModeView@th105@@QAEXXZ'),  # 0x005F6020
    ('?handle_character_event@Komachi@@UAEEH@Z',
     '?handle_event_bridge@KomachiEventView@th105@@QAEEH@Z'),  # 0x00601D20
    ('?update_slot_28@Marisa@@UAEXXZ',
     '?dispatch_action_state_vslot28@MarisaActionStateView@th105@@QAEXXZ'),  # 0x004A3710
    ('?finalize_action@Marisa@@UAEXXZ',
     '?initialize_action_entry@MarisaActionEntryView@th105@@UAEXXZ'),  # 0x004B89C0
    ('?initialize_battle_state@Marisa@@UAEXXZ',
     '?reset_character_state@MarisaRoundResetView@th105@@QAEHXZ'),  # 0x004B8980
    ('?dispatch_input@Marisa@@UAEXXZ',
     '?dispatch_input@MarisaInputPolicyView@th105@@UAEXXZ'),  # 0x004B9FA0
    ('?update_cpu_action_policy@Marisa@@UAEXXZ',
     '?update_cpu_action_policy@MarisaCpuPolicyView@th105@@QAEXXZ'),  # 0x004B4070
    ('?update_control_mode@Marisa@@UAEXXZ',
     '?update_control_mode@MarisaControlModeView@th105@@QAEXXZ'),  # 0x004B8280
    ('?handle_character_event@Marisa@@UAEEH@Z',
     '?handle_event_bridge@MarisaEventView@th105@@QAEEH@Z'),  # 0x004CA980
    ('?update_slot_28@Patchouli@@UAEXXZ',
     '?dispatch_action_state_vslot28@PatchouliActionStateView@th105@@QAEXXZ'),  # 0x0050F200
    ('?finalize_action@Patchouli@@UAEXXZ',
     '?initialize_action_entry@PatchouliActionEntryView@th105@@UAEXXZ'),  # 0x0051D650
    ('?initialize_battle_state@Patchouli@@UAEXXZ',
     '?reset_character_state@PatchouliRoundResetView@th105@@QAEHXZ'),  # 0x0051D5F0
    ('?dispatch_input@Patchouli@@UAEXXZ',
     '?dispatch_input@PatchouliInputPolicyView@th105@@UAEXXZ'),  # 0x0051EF60
    ('?update_cpu_action_policy@Patchouli@@UAEXXZ',
     '?update_default_cpu_action_policy@CpuActionPolicyView@th105@@QAEXXZ'),  # 0x005F1F80
    ('?update_control_mode@Patchouli@@UAEXXZ',
     '?update_control_mode@PatchouliControlModeView@th105@@QAEXXZ'),  # 0x0051CB40
    ('?handle_character_event@Patchouli@@UAEEH@Z',
     '?handle_event_bridge@PatchouliEventView@th105@@QAEEH@Z'),  # 0x0052FDB0
    ('?update_slot_28@Reimu@@UAEXXZ',
     '?run_action_dispatch_root@ReimuActionStatePreludeView@th105@@QAEXXZ'),  # 0x00478FA0
    ('?finalize_action@Reimu@@UAEXXZ',
     '?initialize_action_entry@ReimuFinalizationView@th105@@UAEXXZ'),  # 0x00491C40
    ('?initialize_battle_state@Reimu@@UAEXXZ',
     '?reset_character_state@ReimuRoundResetView@th105@@QAEHXZ'),  # 0x00491BD0
    ('?dispatch_input@Reimu@@UAEXXZ',
     '?dispatch_input@ReimuInputPolicyView@th105@@UAEXXZ'),  # 0x00494810
    ('?update_cpu_action_policy@Reimu@@UAEXXZ',
     '?update_cpu_action_policy@ReimuCpuActionPolicyView@th105@@QAEXXZ'),  # 0x0048D390
    ('?update_control_mode@Reimu@@UAEXXZ',
     '?update_control_mode@ReimuControlModeView@th105@@QAEXXZ'),  # 0x00491450
    ('?handle_character_event@Reimu@@UAEEH@Z',
     '?handle_event_bridge@ReimuEventView@th105@@QAEEH@Z'),  # 0x004A3220
    ('?update_slot_28@Remilia@@UAEXXZ',
     '?dispatch_action_state_vslot28@RemiliaActionStateView@th105@@QAEXXZ'),  # 0x00545090
    ('?finalize_action@Remilia@@UAEXXZ',
     '?initialize_action_entry@RemiliaActionEntryView@th105@@UAEXXZ'),  # 0x00554D50
    ('?initialize_battle_state@Remilia@@UAEXXZ',
     '?reset_character_state@RemiliaAyaRoundResetView@th105@@QAEHXZ'),  # 0x00616FE0
    ('?dispatch_input@Remilia@@UAEXXZ',
     '?dispatch_input@RemiliaInputPolicyView@th105@@UAEXXZ'),  # 0x00556070
    ('?update_cpu_action_policy@Remilia@@UAEXXZ',
     '?update_default_cpu_action_policy@CpuActionPolicyView@th105@@QAEXXZ'),  # 0x005F1F80
    ('?update_control_mode@Remilia@@UAEXXZ',
     '?update_control_mode@RemiliaControlModeView@th105@@QAEXXZ'),  # 0x005547F0
    ('?handle_character_event@Remilia@@UAEEH@Z',
     '?handle_event_bridge@RemiliaEventView@th105@@QAEEH@Z'),  # 0x0055D380
    ('?update_slot_28@Sakuya@@UAEXXZ',
     '?dispatch_action_state_vslot28@SakuyaActionStateView@th105@@QAEXXZ'),  # 0x004CADB0
    ('?finalize_action@Sakuya@@UAEXXZ',
     '?initialize_action_entry@SakuyaActionEntryView@th105@@UAEXXZ'),  # 0x004DE060
    ('?initialize_battle_state@Sakuya@@UAEXXZ',
     '?reset_character_state@SakuyaRoundResetView@th105@@QAEHXZ'),  # 0x004DE030
    ('?dispatch_input@Sakuya@@UAEXXZ',
     '?dispatch_input@SakuyaInputPolicyView@th105@@UAEXXZ'),  # 0x004DF4B0
    ('?update_cpu_action_policy@Sakuya@@UAEXXZ',
     '?update_default_cpu_action_policy@CpuActionPolicyView@th105@@QAEXXZ'),  # 0x005F1F80
    ('?update_control_mode@Sakuya@@UAEXXZ',
     '?update_control_mode@SakuyaControlModeView@th105@@QAEXXZ'),  # 0x004DD7E0
    ('?handle_character_event@Sakuya@@UAEEH@Z',
     '?handle_event_bridge@SakuyaEventView@th105@@QAEEH@Z'),  # 0x004E9B40
    ('?update_slot_28@Suika@@UAEXXZ',
     '?dispatch_action_state_vslot28@SuikaActionStateView@th105@@QAEXXZ'),  # 0x00598990
    ('?finalize_action@Suika@@UAEXXZ',
     '?initialize_action_entry@SuikaActionEntryView@th105@@UAEXXZ'),  # 0x005AD4A0
    ('?initialize_battle_state@Suika@@UAEXXZ',
     '?reset_character_state@SuikaRoundResetView@th105@@QAEHXZ'),  # 0x005AD470
    ('?dispatch_input@Suika@@UAEXXZ',
     '?dispatch_input@SuikaInputPolicyView@th105@@UAEXXZ'),  # 0x005AED00
    ('?update_cpu_action_policy@Suika@@UAEXXZ',
     '?update_default_cpu_action_policy@CpuActionPolicyView@th105@@QAEXXZ'),  # 0x005F1F80
    ('?update_control_mode@Suika@@UAEXXZ',
     '?update_control_mode@SuikaControlModeView@th105@@QAEXXZ'),  # 0x005AC680
    ('?handle_character_event@Suika@@UAEEH@Z',
     '?handle_event_bridge@SuikaEventView@th105@@QAEEH@Z'),  # 0x005BF7D0
    ('?update_slot_28@Tenshi@@UAEXXZ',
     '?dispatch_action_state_vslot28@TenshiActionStateView@th105@@QAEXXZ'),  # 0x0063D3E0
    ('?finalize_action@Tenshi@@UAEXXZ',
     '?initialize_action_entry@TenshiActionEntryView@th105@@UAEXXZ'),  # 0x0064A0A0
    ('?initialize_battle_state@Tenshi@@UAEXXZ',
     '?reset_character_state@TenshiRoundResetView@th105@@QAEHXZ'),  # 0x0064A000
    ('?dispatch_input@Tenshi@@UAEXXZ',
     '?dispatch_input@TenshiInputPolicyView@th105@@UAEXXZ'),  # 0x0064B7A0
    ('?update_cpu_action_policy@Tenshi@@UAEXXZ',
     '?update_default_cpu_action_policy@CpuActionPolicyView@th105@@QAEXXZ'),  # 0x005F1F80
    ('?update_control_mode@Tenshi@@UAEXXZ',
     '?update_control_mode@TenshiControlModeView@th105@@QAEXXZ'),  # 0x00649330
    ('?handle_character_event@Tenshi@@UAEEH@Z',
     '?handle_event_bridge@TenshiEventView@th105@@QAEEH@Z'),  # 0x00659420
    ('?update_slot_28@Udonge@@UAEXXZ',
     '?dispatch_action_state_vslot28@UdongeActionStateView@th105@@QAEXXZ'),  # 0x005BFD50
    ('?finalize_action@Udonge@@UAEXXZ',
     '?initialize_action_entry@UdongeActionEntryView@th105@@QAEXXZ'),  # 0x005D0E60
    ('?initialize_battle_state@Udonge@@UAEXXZ',
     '?reset_character_state@UdongeRoundResetView@th105@@QAEHXZ'),  # 0x005D0E10
    ('?dispatch_input@Udonge@@UAEXXZ',
     '?dispatch_input@UdongeInputPolicyView@th105@@UAEXXZ'),  # 0x005D2C70
    ('?update_cpu_action_policy@Udonge@@UAEXXZ',
     '?update_default_cpu_action_policy@CpuActionPolicyView@th105@@QAEXXZ'),  # 0x005F1F80
    ('?update_control_mode@Udonge@@UAEXXZ',
     '?update_control_mode@UdongeControlModeView@th105@@QAEXXZ'),  # 0x005D06F0
    ('?handle_character_event@Udonge@@UAEEH@Z',
     '?handle_event_bridge@UdongeEventView@th105@@QAEEH@Z'),  # 0x005E1C50
    ('?update_slot_28@Youmu@@UAEXXZ',
     '?dispatch_action_state_vslot28@YoumuActionStateView@th105@@QAEXXZ'),  # 0x00530200
    ('?finalize_action@Youmu@@UAEXXZ',
     '?initialize_action_entry@YoumuFighterActionEntryView@th105@@UAEXXZ'),  # 0x0053A1D0
    ('?initialize_battle_state@Youmu@@UAEXXZ',
     '?reset_character_state@YoumuRoundResetView@th105@@QAEHXZ'),  # 0x0053A160
    ('?dispatch_input@Youmu@@UAEXXZ',
     '?dispatch_input@YoumuInputPolicyView@th105@@UAEXXZ'),  # 0x0053B410
    ('?update_cpu_action_policy@Youmu@@UAEXXZ',
     '?update_default_cpu_action_policy@CpuActionPolicyView@th105@@QAEXXZ'),  # 0x005F1F80
    ('?update_control_mode@Youmu@@UAEXXZ',
     '?update_control_mode@YoumuControlModeView@th105@@QAEXXZ'),  # 0x00539C40
    ('?handle_character_event@Youmu@@UAEEH@Z',
     '?handle_event_bridge@YoumuEventView@th105@@QAEEH@Z'),  # 0x00544BF0
    ('?update_slot_28@Yukari@@UAEXXZ',
     '?dispatch_action_state_vslot28@YukariActionStateView@th105@@QAEXXZ'),  # 0x0057B030
    ('?finalize_action@Yukari@@UAEXXZ',
     '?initialize_action_entry@YukariActionEntryView@th105@@UAEXXZ'),  # 0x0058A4F0
    ('?initialize_battle_state@Yukari@@UAEXXZ',
     '?reset_character_state@YukariRoundResetView@th105@@QAEHXZ'),  # 0x0058A470
    ('?dispatch_input@Yukari@@UAEXXZ',
     '?dispatch_input@YukariInputPolicyView@th105@@UAEXXZ'),  # 0x0058C2E0
    ('?update_cpu_action_policy@Yukari@@UAEXXZ',
     '?update_default_cpu_action_policy@CpuActionPolicyView@th105@@QAEXXZ'),  # 0x005F1F80
    ('?update_control_mode@Yukari@@UAEXXZ',
     '?update_control_mode@YukariControlModeView@th105@@QAEXXZ'),  # 0x005893C0
    ('?handle_character_event@Yukari@@UAEEH@Z',
     '?handle_event_bridge@YukariEventView@th105@@QAEEH@Z'),  # 0x005983B0
    ('?update_slot_28@Yuyuko@@UAEXXZ',
     '?dispatch_action_state_vslot28@YuyukoActionStateView@th105@@QAEXXZ'),  # 0x0055D850
    ('?finalize_action@Yuyuko@@UAEXXZ',
     '?initialize_action_entry@YuyukoActionEntryView@th105@@UAEXXZ'),  # 0x0056C840
    ('?initialize_battle_state@Yuyuko@@UAEXXZ',
     '?reset_character_state@YuyukoRoundResetView@th105@@QAEHXZ'),  # 0x0056C810
    ('?dispatch_input@Yuyuko@@UAEXXZ',
     '?dispatch_input@YuyukoInputPolicyView@th105@@UAEXXZ'),  # 0x0056DEB0
    ('?update_cpu_action_policy@Yuyuko@@UAEXXZ',
     '?update_default_cpu_action_policy@CpuActionPolicyView@th105@@QAEXXZ'),  # 0x005F1F80
    ('?update_control_mode@Yuyuko@@UAEXXZ',
     '?update_control_mode@YuyukoControlModeView@th105@@QAEXXZ'),  # 0x0056C170
    ('?handle_character_event@Yuyuko@@UAEEH@Z',
     '?handle_event_bridge@YuyukoEventView@th105@@QAEEH@Z'),  # 0x0057AB90
    ('?update_slot_28@AliceObject@@UAEXXZ',
     '?update_action_state@AliceObjectUpdateView@th105@@UAEXXZ'),  # 0x004FCAB0
    ('?finalize_action@AliceObject@@UAEXXZ',
     '?initialize_action_entry@AliceObjectEntryView@th105@@UAEXXZ'),  # 0x0050C1C0
    ('?update_slot_28@AyaObject@@UAEXXZ',
     '?update_action_state@AyaObjectActionView@th105@@UAEXXZ'),  # 0x0061A290
    ('?finalize_action@AyaObject@@UAEXXZ',
     '?initialize_action_entry@AyaObjectActionView@th105@@UAEXXZ'),  # 0x0061F0B0
    ('?update_slot_28@IkuObject@@UAEXXZ',
     '?update_action_state@IkuObjectUpdateView@th105@@UAEXXZ'),  # 0x00632C30
    ('?finalize_action@IkuObject@@UAEXXZ',
     '?initialize_action_entry@IkuObjectEntryView@th105@@UAEXXZ'),  # 0x0063B310
    ('?update_slot_28@KomachiObject@@UAEXXZ',
     '?update_action_state@KomachiObjectUpdateView@th105@@UAEXXZ'),  # 0x005F9420
    ('?finalize_action@KomachiObject@@UAEXXZ',
     '?initialize_action_entry@KomachiObjectEntryView@th105@@UAEXXZ'),  # 0x00600390
    ('?update_slot_28@MarisaObject@@UAEXXZ',
     '?update_action_state@MarisaObjectUpdateView@th105@@UAEXXZ'),  # 0x004BBE00
    ('?finalize_action@MarisaObject@@UAEXXZ',
     '?initialize_action_entry@MarisaObjectEntryView@th105@@UAEXXZ'),  # 0x004C8050
    ('?update_slot_28@PatchouliObject@@UAEXXZ',
     '?update_action_state@PatchouliObjectUpdateView@th105@@UAEXXZ'),  # 0x00520890
    ('?finalize_action@PatchouliObject@@UAEXXZ',
     '?initialize_action_entry@PatchouliObjectEntryView@th105@@UAEXXZ'),  # 0x0052D200
    ('?update_slot_28@ReimuObject@@UAEXXZ',
     '?dispatch_action_state@ReimuObject@reimu_object_model@th105@@UAEXXZ'),  # 0x00496540
    ('?finalize_action@ReimuObject@@UAEXXZ',
     '?initialize_action_entry@ReimuObjectActionEntryView@th105@@UAEXXZ'),  # 0x004A1CE0
    ('?update_slot_28@RemiliaObject@@UAEXXZ',
     '?update_action_state@RemiliaObjectUpdateView@th105@@UAEXXZ'),  # 0x00557690
    ('?finalize_action@RemiliaObject@@UAEXXZ',
     '?initialize_action_entry@RemiliaObjectEntryView@th105@@UAEXXZ'),  # 0x0055BE70
    ('?update_slot_28@SakuyaObject@@UAEXXZ',
     '?update_action_state@SakuyaObjectUpdateView@th105@@UAEXXZ'),  # 0x004E0D30
    ('?finalize_action@SakuyaObject@@UAEXXZ',
     '?initialize_action_entry@SakuyaObjectEntryView@th105@@UAEXXZ'),  # 0x004E8060
    ('?update_slot_28@SuikaObject@@UAEXXZ',
     '?update_action_state@SuikaObjectUpdateView@th105@@UAEXXZ'),  # 0x005B0460
    ('?finalize_action@SuikaObject@@UAEXXZ',
     '?initialize_action_entry@SuikaObjectEntryView@th105@@UAEXXZ'),  # 0x005BD380
    ('?update_slot_28@TenshiObject@@UAEXXZ',
     '?update_action_state@TenshiObjectUpdateView@th105@@UAEXXZ'),  # 0x0064CD50
    ('?finalize_action@TenshiObject@@UAEXXZ',
     '?initialize_action_entry@TenshiObjectEntryView@th105@@UAEXXZ'),  # 0x00657150
    ('?update_slot_28@UdongeObject@@UAEXXZ',
     '?update_action_state@UdongeObjectUpdateView@th105@@UAEXXZ'),  # 0x005D46C0
    ('?finalize_action@UdongeObject@@UAEXXZ',
     '?initialize_action_entry@UdongeObjectEntryView@th105@@UAEXXZ'),  # 0x005DF0E0
    ('?update_slot_28@YoumuObject@@UAEXXZ',
     '?update_action_state@YoumuObjectUpdateView@th105@@UAEXXZ'),  # 0x0053CEA0
    ('?finalize_action@YoumuObject@@UAEXXZ',
     '?initialize_action_entry@YoumuObjectActionEntryView@th105@@UAEXXZ'),  # 0x00543670
    ('?update_slot_28@YukariObject@@UAEXXZ',
     '?update_action_state@YukariObjectUpdateView@th105@@UAEXXZ'),  # 0x0058DB80
    ('?finalize_action@YukariObject@@UAEXXZ',
     '?initialize_action_entry@YukariObjectEntryView@th105@@UAEXXZ'),  # 0x005964C0
    ('?update_slot_28@YuyukoObject@@UAEXXZ',
     '?update_action_state@YuyukoObjectUpdateView@th105@@UAEXXZ'),  # 0x0056F700
    ('?finalize_action@YuyukoObject@@UAEXXZ',
     '?initialize_action_entry@YuyukoObjectEntryView@th105@@UAEXXZ'),  # 0x00578000
    ('?preallocate_object_pool@?$TObjectManagerBase@VReimuObject@@VCharacterObject@@@@QAEXI@Z',
     '?preallocate_object_pool@ReimuObjectManagerBase@th105@@QAEXI@Z'),  # 0x004936D0
    ('?spawn_object@?$CharacterObjectManager@VReimu@@VReimuObject@@@@UAEPAVCharacterObject@@PAV2@0HMMCEPBIH@Z',
     '?spawn_object@ReimuObjectManager@th105@@QAEPAVReimuObject@@PAV3@0HMMCEPBIH@Z'),  # 0x004938D0
    ('?preallocate_object_pool@?$TObjectManagerBase@VMarisaObject@@VCharacterObject@@@@QAEXI@Z',
     '?preallocate_object_pool@MarisaObjectManagerBase@th105@@QAEXI@Z'),  # 0x004B9C90
    ('?spawn_object@?$CharacterObjectManager@VMarisa@@VMarisaObject@@@@UAEPAVCharacterObject@@PAV2@0HMMCEPBIH@Z',
     '?spawn_object@MarisaObjectManager@th105@@QAEPAVMarisaObject@@PAV3@0HMMCEPBIH@Z'),  # 0x004B9DB0
    ('?preallocate_object_pool@?$TObjectManagerBase@VSakuyaObject@@VCharacterObject@@@@QAEXI@Z',
     '?preallocate_object_pool@SakuyaObjectManagerBase@th105@@QAEXI@Z'),  # 0x004DF1B0
    ('?spawn_object@?$CharacterObjectManager@VSakuya@@VSakuyaObject@@@@UAEPAVCharacterObject@@PAV2@0HMMCEPBIH@Z',
     '?spawn_object@SakuyaObjectManager@th105@@QAEPAVSakuyaObject@@PAV3@0HMMCEPBIH@Z'),  # 0x004DF2C0
    ('?preallocate_object_pool@?$TObjectManagerBase@VAliceObject@@VCharacterObject@@@@QAEXI@Z',
     '?preallocate_object_pool@AliceObjectManagerBase@th105@@QAEXI@Z'),  # 0x004FA9C0
    ('?spawn_object@?$CharacterObjectManager@VAlice@@VAliceObject@@@@UAEPAVCharacterObject@@PAV2@0HMMCEPBIH@Z',
     '?spawn_object@AliceObjectManager@th105@@QAEPAVAliceObject@@PAV3@0HMMCEPBIH@Z'),  # 0x004FAAD0
    ('?preallocate_object_pool@?$TObjectManagerBase@VPatchouliObject@@VCharacterObject@@@@QAEXI@Z',
     '?preallocate_object_pool@PatchouliObjectManagerBase@th105@@QAEXI@Z'),  # 0x0051EC60
    ('?spawn_object@?$CharacterObjectManager@VPatchouli@@VPatchouliObject@@@@UAEPAVCharacterObject@@PAV2@0HMMCEPBIH@Z',
     '?spawn_object@PatchouliObjectManager@th105@@QAEPAVPatchouliObject@@PAV3@0HMMCEPBIH@Z'),  # 0x0051ED70
    ('?preallocate_object_pool@?$TObjectManagerBase@VYoumuObject@@VCharacterObject@@@@QAEXI@Z',
     '?preallocate_object_pool@YoumuObjectManagerBase@th105@@QAEXI@Z'),  # 0x0053B020
    ('?spawn_object@?$CharacterObjectManager@VYoumu@@VYoumuObject@@@@UAEPAVCharacterObject@@PAV2@0HMMCEPBIH@Z',
     '?spawn_object@YoumuObjectManager@th105@@QAEPAVYoumuObject@@PAV3@0HMMCEPBIH@Z'),  # 0x0053B1C0
    ('?preallocate_object_pool@?$TObjectManagerBase@VRemiliaObject@@VCharacterObject@@@@QAEXI@Z',
     '?preallocate_object_pool@RemiliaObjectManagerBase@th105@@QAEXI@Z'),  # 0x00555D70
    ('?spawn_object@?$CharacterObjectManager@VRemilia@@VRemiliaObject@@@@UAEPAVCharacterObject@@PAV2@0HMMCEPBIH@Z',
     '?spawn_object@RemiliaObjectManager@th105@@QAEPAVRemiliaObject@@PAV3@0HMMCEPBIH@Z'),  # 0x00555E80
    ('?preallocate_object_pool@?$TObjectManagerBase@VYuyukoObject@@VCharacterObject@@@@QAEXI@Z',
     '?preallocate_object_pool@YuyukoObjectManagerBase@th105@@QAEXI@Z'),  # 0x0056DBA0
    ('?spawn_object@?$CharacterObjectManager@VYuyuko@@VYuyukoObject@@@@UAEPAVCharacterObject@@PAV2@0HMMCEPBIH@Z',
     '?spawn_object@YuyukoObjectManager@th105@@QAEPAVYuyukoObject@@PAV3@0HMMCEPBIH@Z'),  # 0x0056DCB0
    ('?preallocate_object_pool@?$TObjectManagerBase@VYukariObject@@VCharacterObject@@@@QAEXI@Z',
     '?preallocate_object_pool@YukariObjectManagerBase@th105@@QAEXI@Z'),  # 0x0058BD00
    ('?spawn_object@?$CharacterObjectManager@VYukari@@VYukariObject@@@@UAEPAVCharacterObject@@PAV2@0HMMCEPBIH@Z',
     '?spawn_object@YukariObjectManager@th105@@QAEPAVYukariObject@@PAV3@0HMMCEPBIH@Z'),  # 0x0058BF80
    ('?preallocate_object_pool@?$TObjectManagerBase@VSuikaObject@@VCharacterObject@@@@QAEXI@Z',
     '?preallocate_object_pool@SuikaObjectManagerBase@th105@@QAEXI@Z'),  # 0x005AEA00
    ('?spawn_object@?$CharacterObjectManager@VSuika@@VSuikaObject@@@@UAEPAVCharacterObject@@PAV2@0HMMCEPBIH@Z',
     '?spawn_object@SuikaObjectManager@th105@@QAEPAVSuikaObject@@PAV3@0HMMCEPBIH@Z'),  # 0x005AEB10
    ('?preallocate_object_pool@?$TObjectManagerBase@VUdongeObject@@VCharacterObject@@@@QAEXI@Z',
     '?preallocate_object_pool@UdongeObjectManagerBase@th105@@QAEXI@Z'),  # 0x005D2950
    ('?spawn_object@?$CharacterObjectManager@VUdonge@@VUdongeObject@@@@UAEPAVCharacterObject@@PAV2@0HMMCEPBIH@Z',
     '?spawn_object@UdongeObjectManager@th105@@QAEPAVUdongeObject@@PAV3@0HMMCEPBIH@Z'),  # 0x005D2A80
    ('?preallocate_object_pool@?$TObjectManagerBase@VKomachiObject@@VCharacterObject@@@@QAEXI@Z',
     '?preallocate_object_pool@KomachiObjectManagerBase@th105@@QAEXI@Z'),  # 0x005F77B0
    ('?spawn_object@?$CharacterObjectManager@VKomachi@@VKomachiObject@@@@UAEPAVCharacterObject@@PAV2@0HMMCEPBIH@Z',
     '?spawn_object@KomachiObjectManager@th105@@QAEPAVKomachiObject@@PAV3@0HMMCEPBIH@Z'),  # 0x005F78C0
    ('?preallocate_object_pool@?$TObjectManagerBase@VAyaObject@@VCharacterObject@@@@QAEXI@Z',
     '?preallocate_object_pool@AyaObjectManagerBase@th105@@QAEXI@Z'),  # 0x00618180
    ('?spawn_object@?$CharacterObjectManager@VAya@@VAyaObject@@@@UAEPAVCharacterObject@@PAV2@0HMMCEPBIH@Z',
     '?spawn_object@AyaObjectManager@th105@@QAEPAVAyaObject@@PAV3@0HMMCEPBIH@Z'),  # 0x00618470
    ('?preallocate_object_pool@?$TObjectManagerBase@VIkuObject@@VCharacterObject@@@@QAEXI@Z',
     '?preallocate_object_pool@IkuObjectManagerBase@th105@@QAEXI@Z'),  # 0x00631030
    ('?spawn_object@?$CharacterObjectManager@VIku@@VIkuObject@@@@UAEPAVCharacterObject@@PAV2@0HMMCEPBIH@Z',
     '?spawn_object@IkuObjectManager@th105@@QAEPAVIkuObject@@PAV3@0HMMCEPBIH@Z'),  # 0x00631140
    ('?preallocate_object_pool@?$TObjectManagerBase@VTenshiObject@@VCharacterObject@@@@QAEXI@Z',
     '?preallocate_object_pool@TenshiObjectManagerBase@th105@@QAEXI@Z'),  # 0x0064B400
    ('?spawn_object@?$CharacterObjectManager@VTenshi@@VTenshiObject@@@@UAEPAVCharacterObject@@PAV2@0HMMCEPBIH@Z',
     '?spawn_object@TenshiObjectManager@th105@@QAEPAVTenshiObject@@PAV3@0HMMCEPBIH@Z'),  # 0x0064B580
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
     '?set_velocity_polar@CharacterObjectRuntime@th105@@QAEXMM@Z'),  # 0x00435160
    ('?set_components@EffectObjectMotionView@th105@@QAEXMM@Z',
     '?set_velocity_polar@CharacterObjectRuntime@th105@@QAEXMM@Z'),  # 0x00435160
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
    ('?update_background_pattern@th105@@YAXH@Z',
     '?update_weather_emission@th105@@YAXH@Z'),  # 0x00660B30
    ('?dispatch_info_state@InfoEffectUpdateView@th105@@QAEXH@Z',
     '?set_scene_state@InfoEffectGlobalCalls@th105@@QAEXH@Z'),  # 0x006609F0
    ('?emit_info_effect@InfoEffectUpdateView@th105@@QAEPAVInfoEffectObject@@HMMHH@Z',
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
    ('?configure_watch_player@LoadingPlayer2InputView@th105@@QAEXCPAUMatchSetup@2@@Z',
     '?configure_watch_player@BattleInputGate@th105@@QAEXCPAUMatchSetup@2@@Z'),  # 0x0042BC40
)


def win(path):
    return 'Z:' + str(path).replace('/', '\\')


def run(tool, args, name, out=OUT):
    response = out / f'{name}.rsp'
    log = out / f'{name}.log'
    response.write_bytes(('\r\n'.join(subprocess.list2cmdline([a]) for a in args) + '\r\n').encode('ascii'))
    env = {k: v for k, v in os.environ.items() if k not in (
        'CL', '_CL_', 'LINK', '_LINK_', 'INCLUDE', 'LIB', 'LIBPATH', 'WINEPREFIX', 'WINEARCH')}
    with log.open('wb') as stream:
        status = subprocess.run([str(ROOT / 'scripts/shared_runtime.py'), 'wine', '--',
                                 str(tool), '@' + win(response)], cwd=ROOT, env=env,
                                stdout=stream, stderr=subprocess.STDOUT,
                                timeout=600 if name == 'compile' else 180).returncode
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
        ('battle_object_effect_blob', 0x006C2DB8, 0x4D0),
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
    variant = parser.add_argument_group(
        'link-layout variants', 'relink the objects of the last full build under '
        'build/game-link/variants/NAME/ to check position independence')
    variant.add_argument('--variant', metavar='NAME', help='link only, into this variant directory')
    variant.add_argument('--reverse-objects', action='store_true',
                         help='pass the game objects to the linker in reverse order')
    variant.add_argument('--relocatable', action='store_true',
                         help='keep base relocations (/FIXED:NO) so absolute references can be audited')
    variant.add_argument('--base', default='0x400000', help='image base (default 0x400000)')
    parser.add_argument('--jobs', type=int, default=12, help='parallel compiler processes (default 12)')
    args = parser.parse_args()
    if not args.variant and (args.reverse_objects or args.relocatable or args.base != '0x400000'):
        parser.error('layout options need --variant')
    if not args.dlltool:
        parser.error('install LLVM dlltool or supply --dlltool')
    dx_libs = [args.dx_lib_dir.resolve() / f'lib{name}.a' for name in ('dinput8', 'dxguid')]
    for lib in dx_libs:
        if not lib.is_file():
            parser.error(f'missing x86 import library: {lib}')
    msvc, _ = pinned_tools(static=True)
    sdk = msvc / 'PlatformSDK'
    upstream_boost.verified_sources(ROOT, upstream_boost.load_lock(ROOT))
    upstream_boost_sources.verified_sources(ROOT)
    upstream_boost.verified_instance(ROOT)
    sources = [ROOT / 'src' / source for source in SOURCES]
    sources.extend(ROOT / source for source in upstream_boost_sources.PROBES.values())
    sources.append(ROOT / upstream_boost.RELEASE_INSTANCE_PROBE)
    includes = [ROOT / 'src', ROOT / 'src/ui', msvc / 'include', sdk / 'Include',
                ROOT / 'third_party/zlib-1.2.3', ROOT / upstream_boost.FOLDER,
                ROOT / upstream_boost_sources.INCLUDE]
    objects = OUT / 'obj'
    objects.mkdir(parents=True, exist_ok=True)
    effect_source = OUT / 'battle_effect_program.cpp'
    resources = OUT / 'th105.res'
    if args.variant:
        sources.append(effect_source)
        missing = [p for p in [resources, *(objects / (q.stem + '.obj') for q in sources)] if not p.is_file()]
        if missing:
            parser.error(f'run a full build first; missing {missing[0].relative_to(ROOT)}')
        out = ROOT / 'build/game-link/variants' / args.variant
        out.mkdir(parents=True, exist_ok=True)
        image = out / 'th105-game.exe'
        image.unlink(missing_ok=True)
        dx_libs.extend(OUT / f'{dll}.lib' for dll in ('d3d9', 'd3dx9_33'))
        main_image = OUT / 'th105-game.exe'
        png = png_libraries({'link_png_sdk': True, 'link_runtime': 'static'}, main_image, generate=True)
        xiph = xiph_libraries({'link_xiph_sdk': True, 'link_runtime': 'static'}, main_image, generate=True)
        game_objects = [objects / (p.stem + '.obj') for p in sources]
        if args.reverse_objects:
            game_objects.reverse()
        return link(msvc, sdk, image, game_objects, resources, dx_libs, png + xiph, out, [
            '/FIXED:NO' if args.relocatable else '/FIXED', f'/BASE:{args.base}'])
    image = OUT / 'th105-game.exe'
    image.unlink(missing_ok=True)
    (OUT / 'link.log').unlink(missing_ok=True)
    dx_libs.extend(build_dx_imports(args.dlltool))
    write_game_resources(resources)
    write_battle_effect_source(effect_source)
    sources.append(effect_source)
    code = run(msvc / 'bin/cl.exe', [
        '/nologo', '/c', f'/MP{args.jobs}', '/O2', '/GL', '/Gy', '/GS', '/GR', '/EHsc', '/MT',
        '/DTH105_BATTLE_THREAD_RUNTIME_ELSEWHERE', '/DTH105_CRITICAL_SECTION_RUNTIME_ELSEWHERE',
        '/DTH105_DESIGN_LOOKUP_ELSEWHERE', '/DTH105_TEXTURE_LOADER_ELSEWHERE',
        '/DTH105_SCRIPT_LIFETIME_ELSEWHERE', '/DTH105_WAVE_MERGED', '/DTH105_ARCHIVE_READER_ELSEWHERE',
        '/DTH105_RESOURCE_TOKEN_MANAGER_EXTERNAL', '/DTH105_DS_BUFFER_ELSEWHERE',
        '/DTH105_BGM_RUNTIME_ELSEWHERE', '/DTH105_PAT_RECORD_LIFETIME_ELSEWHERE',
        '/DTH105_INPUT_SELECTION_RUNTIME_ELSEWHERE', '/DTH105_MENU_CURSOR_BINDINGS_ELSEWHERE',
        '/DTH105_SPELL_CARD_CSV_LOAD_ELSEWHERE', '/DTH105_CHARACTER_EX_LIFETIME_ELSEWHERE',
        '/DTH105_MENU_OVERLAY_LEAVES_ELSEWHERE', '/DTH105_LINK_NATIVE_GAME',
        '/DBOOST_ALL_NO_LIB', '/DBOOST_DISABLE_ASSERTS',
        *('/I' + win(p) for p in includes), '/Fo' + win(objects) + '\\', *(win(p) for p in sources),
    ], 'compile')
    if code:
        return code
    png = png_libraries({'link_png_sdk': True, 'link_runtime': 'static'}, image, generate=True)
    xiph = xiph_libraries({'link_xiph_sdk': True, 'link_runtime': 'static'}, image, generate=True)
    return link(msvc, sdk, image, [objects / (p.stem + '.obj') for p in sources], resources,
                dx_libs, png + xiph, OUT, ['/BASE:0x400000'])


def link(msvc, sdk, image, game_objects, resources, dx_libs, sdk_libraries, out, layout):
    return run(msvc / 'bin/link.exe', [
        '/nologo', '/LTCG', '/SUBSYSTEM:WINDOWS', '/MACHINE:X86', *layout, '/OPT:REF', '/MANIFEST:NO',
        '/MAP:' + win(image.with_suffix('.map')), '/OUT:' + win(image),
        '/LIBPATH:' + win(msvc / 'lib'), '/LIBPATH:' + win(sdk / 'Lib'),
        *(win(p) for p in game_objects), win(resources),
        'Kernel32.Lib', 'User32.Lib', 'Gdi32.Lib', 'WinMM.Lib', 'Shell32.Lib', 'Ole32.Lib',
        'OleAut32.Lib', 'Imm32.Lib', 'AdvAPI32.Lib', 'WS2_32.Lib', 'WinINet.Lib',
        *(win(p) for p in dx_libs), *(win(ROOT / entry['path']) for entry in sdk_libraries),
        *(f'/ALTERNATENAME:{view}={owner}' for view, owner in LINK_ALIASES),
    ], 'link', out)


if __name__ == '__main__':
    raise SystemExit(main())
