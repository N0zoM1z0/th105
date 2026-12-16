#include "NetworkOwners.hpp"
#include "config/ScoreData.hpp"

namespace th105 {

CNetworkBase::CNetworkBase()
    : texture_278(0)
{
    state_3a4 = 0;
    state_3ac = 0;
    queue_pair_20c.slots_08[0].input_01c = input_records_1f0;
    queue_pair_20c.slots_08[1].input_01c = input_records_1f0 + 8;
    queue_pair_20c.slots_08[0].side_004 = 0;
    queue_pair_20c.slots_08[1].side_004 = 1;
    score_value_3b0 = get_score_data()->flags_04;
}

} // namespace th105
