#include "battle/scenario/ScenarioData.hpp"
#include "ScenarioCommandIds.hpp"

namespace th105 {

unsigned char CScenarioData::select_label(std::string label)
{
    script.seek(0);
    for (;;) {
        CCommandBase *command = script.next_command();
        if (command == 0)
            return 0;
        if (command->command_id == ScenarioLabel &&
            static_cast<TCommand1<std::string> *>(command)->arg0.compare(label) == 0)
            return 1;
    }
}

} // namespace th105
