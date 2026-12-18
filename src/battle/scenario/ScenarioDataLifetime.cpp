// Canonical JP1.06a CScenarioData member destruction. The destructor is
// implicit: no redundant vptr publication or hand-authored cleanup sequence.
#include "battle/scenario/ScenarioFontView.hpp"
extern "C" const char profile_ui_effect_label[];
namespace th105 {
// Unmapped emission helper only. It instantiates the implicit C++ destructor;
// no target address, authored bytes or runtime call is assigned to this helper.
void destroy_scenario_lifetime_probe(CScenarioData *value) { delete value; }

// Register the scenario commands before configuring the font for script text.
CScenarioData::CScenarioData()
{
 script.register_command<TCommand1<std::string> >(1, "");
 script.register_command<TCommand1<std::string> >(0, "Label");
 script.register_command<CComCharacter >(2, "Character");
 script.register_command<TCommand2<std::string, std::string> >(3, "Face");
 script.register_command<TCommand2<std::string, int> >(4, "Action");
 script.register_command<TCommand4<std::string, int, float, float> >(5, "Object");
 script.register_command<TCommand2<int, int> >(6, "Stage");
 script.register_command<TCommand1<std::string> >(9, "Bgm");
 script.register_command<TCommand1<std::string> >(9, "PlayBgm");
 script.register_command<CCommand0 >(10, "StopBgm");
 script.register_command<TCommand2<int, int> >(11, "FadeBgm");
 script.register_command<TCommand3<std::string, int, bool> >(13, "CrossFadeBgm");
 script.register_command<TCommand2<std::string, int> >(12, "PlaySE");
 script.register_command<TCommand1<std::string> >(7, "Background");
 script.register_command<TCommand3<std::string, int, int> >(8, "CG");
 script.register_command<TCommand1<int> >(14, "Sleep");
 script.register_command<TCommand1<int> >(15, "Next");
 script.register_command<TCommand4<std::string, int, int, int> >(16, "Font");
 script.register_command<TCommand1<std::string> >(17, "Color");
 script.register_command<TCommand4<unsigned char, unsigned char, unsigned char, unsigned char> >(18, "Window");
 script.register_command<TCommand1<int> >(19, "Hide");
 script.register_command<CCommand0 >(20, "Result");
 script.register_command<CCommand0 >(21, "StaffRoll");
 script.register_command<CCommand0 >(22, "End");
    effect_config.set_face(profile_ui_effect_label);
    effect_config.count_108 = 24;
    effect_config.set_colors(255, 255, 255, 0, 0, 0);
    effect_config.set_origin(0, 8);
    effect_config.set_spacing(0, 8);
    effect_config.flag_111 = 1;
    effect_owner.configure(scenario_font_config(&effect_config));
}
}
