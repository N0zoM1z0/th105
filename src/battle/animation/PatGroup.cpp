#include "PatResourceContracts.hpp"

namespace th105 {

PatGroup::PatGroup()
{
    records.clear();
    command_gate_or_clash_value = 0;
    input_window_or_clash_rank = 0;
}

PatGroup::~PatGroup()
{
    records.clear();
}

} // namespace th105
