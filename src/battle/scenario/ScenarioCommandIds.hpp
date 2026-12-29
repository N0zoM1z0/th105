#pragma once

namespace th105 {

// IDs registered by CScenarioData for battle scenario scripts, not scene timelines.
enum ScenarioCommandId {
    ScenarioLabel = 0,
    ScenarioDialogue = 1, // Fallback for lines without a registered command name.
    ScenarioCharacter = 2,
    ScenarioFace = 3,
    ScenarioAction = 4,
    ScenarioObject = 5,
    ScenarioStage = 6,
    ScenarioBackground = 7,
    ScenarioCg = 8,
    ScenarioPlayBgm = 9, // Both Bgm and PlayBgm.
    ScenarioStopBgm = 10,
    ScenarioFadeBgm = 11,
    ScenarioPlaySound = 12,
    ScenarioCrossFadeBgm = 13,
    ScenarioSleep = 14,
    ScenarioNext = 15,
    ScenarioFont = 16,
    ScenarioColor = 17,
    ScenarioWindow = 18,
    ScenarioHide = 19,
    ScenarioResult = 20,
    ScenarioStaffRoll = 21,
    ScenarioEnd = 22
};

} // namespace th105
