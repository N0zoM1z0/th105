#include "NetworkOwners.hpp"
#include "config/ScoreData.hpp"

namespace th105 {

CNetworkBase::CNetworkBase() : texture(0)
{
    peer_joined = 0;
    join_reply_code = 0;
    setup.sides[0].transition_link = &links[0];
    setup.sides[1].transition_link = &links[1];
    setup.sides[0].player_index = 0;
    setup.sides[1].player_index = 1;
    score_flags = get_score_data()->story_progress_flags;
}

} // namespace th105
