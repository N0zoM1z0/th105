#include "ui/scene/SceneRenderClusterRuntime.hpp"
#include "ui/scene/SceneTimelineCommands.hpp"

#include <utility>


template <class Command>
void CScript::register_command(int command_id, std::string name)
{
    if (name.compare("") == 0) {
        if (default_factory != 0)
            delete default_factory;
        default_factory = new CCommandFactory<Command>(command_id);
    } else {
        CCommandFactoryBase *factory =
            new CCommandFactory<Command>(command_id);
        commands.insert(
            std::pair<std::string, CCommandFactoryBase *>(name, factory));
    }
}


template void CScript::register_command<TCommand2<int, int> >(
    int, std::string);
template void CScript::register_command<TCommand1<std::string> >(
    int, std::string);
template void CScript::register_command<
    TCommand5<int, std::string, int, int, int> >(int, std::string);
template void CScript::register_command<
    TCommand5<int, float, float, float, int> >(int, std::string);
template void CScript::register_command<
    TCommand5<int, float, float, int, int> >(int, std::string);
template void CScript::register_command<CCommand0>(int, std::string);
template void CScript::register_command<TCommand1<int> >(int, std::string);
template void CScript::register_command<CComCharacter>(int, std::string);
template void CScript::register_command<TCommand2<std::string, std::string> >(
    int, std::string);
template void CScript::register_command<TCommand2<std::string, int> >(
    int, std::string);
template void CScript::register_command<
    TCommand4<std::string, int, float, float> >(int, std::string);
template void CScript::register_command<
    TCommand3<std::string, int, bool> >(int, std::string);
template void CScript::register_command<
    TCommand3<std::string, int, int> >(int, std::string);
template void CScript::register_command<
    TCommand4<std::string, int, int, int> >(int, std::string);
template void CScript::register_command<
    TCommand4<unsigned char, unsigned char, unsigned char, unsigned char> >(
        int, std::string);


namespace th105 {

void SceneRenderCluster::register_builtin_commands()
{
    script_18.register_command<TCommand2<int, int> >(TimelineTempo, "bpm");
    script_18.register_command<TCommand1<std::string> >(TimelineMusic, "bgm");
    script_18.register_command<TCommand5<int, std::string, int, int, int> >(
        TimelinePicture, "pic");
    script_18.register_command<TCommand5<int, float, float, float, int> >(TimelineTranslateX, "x");
    script_18.register_command<TCommand5<int, float, float, float, int> >(TimelineTranslateY, "y");
    script_18.register_command<TCommand5<int, float, float, float, int> >(TimelineUvWidth, "u");
    script_18.register_command<TCommand5<int, float, float, float, int> >(TimelineUvHeight, "v");
    script_18.register_command<TCommand5<int, float, float, int, int> >(TimelineRed, "r");
    script_18.register_command<TCommand5<int, float, float, int, int> >(TimelineGreen, "g");
    script_18.register_command<TCommand5<int, float, float, int, int> >(TimelineBlue, "b");
    script_18.register_command<TCommand5<int, float, float, int, int> >(
        TimelineAlpha, "alpha");
    script_18.register_command<TCommand5<int, float, float, float, int> >(
        TimelineScaleX, "sx");
    script_18.register_command<TCommand5<int, float, float, float, int> >(
        TimelineScaleY, "sy");
    script_18.register_command<TCommand5<int, float, float, float, int> >(
        TimelineRotate, "angle");
    script_18.register_command<CCommand0>(TimelinePlay, "play");
    script_18.register_command<TCommand2<int, int> >(TimelineFrameInterval, "interval");
    script_18.register_command<TCommand1<int> >(TimelineNotify, "notify");
    script_18.register_command<TCommand1<int> >(TimelineEnd, "end");
}

} // namespace th105
