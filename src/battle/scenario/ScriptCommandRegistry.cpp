#include "ui/scene/SceneTimelinePlayer.hpp"
#include "ui/scene/SceneTimelineCommands.hpp"

#include <utility>

template <class Command> void CScript::register_command(int command_id, std::string name)
{
    if (name.compare("") == 0) {
        if (default_factory != 0)
            delete default_factory;
        default_factory = new CCommandFactory<Command>(command_id);
    } else {
        CCommandFactoryBase *factory = new CCommandFactory<Command>(command_id);
        commands.insert(std::pair<std::string, CCommandFactoryBase *>(name, factory));
    }
}

template void CScript::register_command<TCommand2<int, int> >(int, std::string);
template void CScript::register_command<TCommand1<std::string> >(int, std::string);
template void CScript::register_command<TCommand5<int, std::string, int, int, int> >(int,
                                                                                     std::string);
template void CScript::register_command<TCommand5<int, float, float, float, int> >(int,
                                                                                   std::string);
template void CScript::register_command<TCommand5<int, float, float, int, int> >(int, std::string);
template void CScript::register_command<CCommand0>(int, std::string);
template void CScript::register_command<TCommand1<int> >(int, std::string);
template void CScript::register_command<CComCharacter>(int, std::string);
template void CScript::register_command<TCommand2<std::string, std::string> >(int, std::string);
template void CScript::register_command<TCommand2<std::string, int> >(int, std::string);
template void CScript::register_command<TCommand4<std::string, int, float, float> >(int,
                                                                                    std::string);
template void CScript::register_command<TCommand3<std::string, int, bool> >(int, std::string);
template void CScript::register_command<TCommand3<std::string, int, int> >(int, std::string);
template void CScript::register_command<TCommand4<std::string, int, int, int> >(int, std::string);
template void
CScript::register_command<TCommand4<unsigned char, unsigned char, unsigned char, unsigned char> >(
    int, std::string);

namespace th105 {

void SceneTimelinePlayer::register_builtin_commands()
{
    timeline_script.register_command<TCommand2<int, int> >(TimelineTempo, "bpm");
    timeline_script.register_command<TCommand1<std::string> >(TimelineMusic, "bgm");
    timeline_script.register_command<TCommand5<int, std::string, int, int, int> >(TimelinePicture,
                                                                                  "pic");
    timeline_script.register_command<TCommand5<int, float, float, float, int> >(TimelineTranslateX,
                                                                                "x");
    timeline_script.register_command<TCommand5<int, float, float, float, int> >(TimelineTranslateY,
                                                                                "y");
    timeline_script.register_command<TCommand5<int, float, float, float, int> >(TimelineUvWidth,
                                                                                "u");
    timeline_script.register_command<TCommand5<int, float, float, float, int> >(TimelineUvHeight,
                                                                                "v");
    timeline_script.register_command<TCommand5<int, float, float, int, int> >(TimelineRed, "r");
    timeline_script.register_command<TCommand5<int, float, float, int, int> >(TimelineGreen, "g");
    timeline_script.register_command<TCommand5<int, float, float, int, int> >(TimelineBlue, "b");
    timeline_script.register_command<TCommand5<int, float, float, int, int> >(TimelineAlpha,
                                                                              "alpha");
    timeline_script.register_command<TCommand5<int, float, float, float, int> >(TimelineScaleX,
                                                                                "sx");
    timeline_script.register_command<TCommand5<int, float, float, float, int> >(TimelineScaleY,
                                                                                "sy");
    timeline_script.register_command<TCommand5<int, float, float, float, int> >(TimelineRotate,
                                                                                "angle");
    timeline_script.register_command<CCommand0>(TimelinePlay, "play");
    timeline_script.register_command<TCommand2<int, int> >(TimelineFrameInterval, "interval");
    timeline_script.register_command<TCommand1<int> >(TimelineNotify, "notify");
    timeline_script.register_command<TCommand1<int> >(TimelineEnd, "end");
}

} // namespace th105
