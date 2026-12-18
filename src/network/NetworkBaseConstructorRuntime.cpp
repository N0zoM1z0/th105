#include "NetworkOwners.hpp"
#include "config/ScoreData.hpp"

namespace th105 {

CNetworkBase::CNetworkBase()
    : texture(0)
{
    state_3a4 = 0;
    state_3ac = 0;
    queue_pair.slots_08[0].input_01c = input_records;
    queue_pair.slots_08[1].input_01c = input_records + 8;
    queue_pair.slots_08[0].side = 0;
    queue_pair.slots_08[1].side = 1;
    score_value = get_score_data()->flags_04;
}

} // namespace th105
