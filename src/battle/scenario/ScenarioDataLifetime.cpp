// Canonical JP1.06a CScenarioData member destruction. The destructor is
// implicit: no redundant vptr publication or hand-authored cleanup sequence.
#include "battle/scenario/ScenarioData.hpp"
#include "ScenarioCommandIds.hpp"
extern "C" const char profile_ui_effect_label[];
namespace th105 {
// Unmapped emission helper only. It instantiates the implicit C++ destructor;
// no target address, authored bytes or runtime call is assigned to this helper.
void destroy_scenario_lifetime_probe(CScenarioData *value) { delete value; }

// Register the scenario commands before configuring the font for script text.
CScenarioData::CScenarioData()
{
    script.register_command<TCommand1<std::string> >(ScenarioDialogue, "");
    script.register_command<TCommand1<std::string> >(ScenarioLabel, "Label");
    script.register_command<CComCharacter >(ScenarioCharacter, "Character");
    script.register_command<TCommand2<std::string, std::string> >(ScenarioFace, "Face");
    script.register_command<TCommand2<std::string, int> >(ScenarioAction, "Action");
    script.register_command<TCommand4<std::string, int, float, float> >(ScenarioObject, "Object");
    script.register_command<TCommand2<int, int> >(ScenarioStage, "Stage");
    script.register_command<TCommand1<std::string> >(ScenarioPlayBgm, "Bgm");
    script.register_command<TCommand1<std::string> >(ScenarioPlayBgm, "PlayBgm");
    script.register_command<CCommand0 >(ScenarioStopBgm, "StopBgm");
    script.register_command<TCommand2<int, int> >(ScenarioFadeBgm, "FadeBgm");
    script.register_command<TCommand3<std::string, int, bool> >(ScenarioCrossFadeBgm, "CrossFadeBgm");
    script.register_command<TCommand2<std::string, int> >(ScenarioPlaySound, "PlaySE");
    script.register_command<TCommand1<std::string> >(ScenarioBackground, "Background");
    script.register_command<TCommand3<std::string, int, int> >(ScenarioCg, "CG");
    script.register_command<TCommand1<int> >(ScenarioSleep, "Sleep");
    script.register_command<TCommand1<int> >(ScenarioNext, "Next");
    script.register_command<TCommand4<std::string, int, int, int> >(ScenarioFont, "Font");
    script.register_command<TCommand1<std::string> >(ScenarioColor, "Color");
    script.register_command<TCommand4<unsigned char, unsigned char, unsigned char, unsigned char> >(ScenarioWindow, "Window");
    script.register_command<TCommand1<int> >(ScenarioHide, "Hide");
    script.register_command<CCommand0 >(ScenarioResult, "Result");
    script.register_command<CCommand0 >(ScenarioStaffRoll, "StaffRoll");
    script.register_command<CCommand0 >(ScenarioEnd, "End");
    dialogue_font_config.set_face(profile_ui_effect_label);
    dialogue_font_config.height_108 = 24;
    dialogue_font_config.set_colors(255, 255, 255, 0, 0, 0);
    dialogue_font_config.set_origin(0, 8);
    dialogue_font_config.set_spacing(0, 8);
    dialogue_font_config.outline = 1;
    dialogue_font.configure(&dialogue_font_config);
}
}
