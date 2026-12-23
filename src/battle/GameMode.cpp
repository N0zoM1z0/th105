#include "GameMode.hpp"
#include "input/InputSelection.hpp"
#include "battle/GameMode.hpp"

namespace th105 {

GameMode g_game_mode;
MatchSetup g_match_setup;
unsigned g_session_replay_option;
CNetworkBase *g_network_session;

GameMode get_game_mode()
{
    return g_game_mode;
}

MatchSetup *get_match_setup()
{
    return &g_match_setup;
}

unsigned get_session_replay_option()
{
    return g_session_replay_option;
}

void set_session_replay_option(unsigned value)
{
    g_session_replay_option = value;
}

CNetworkBase *get_network_session()
{
    return g_network_session;
}

} // namespace th105
