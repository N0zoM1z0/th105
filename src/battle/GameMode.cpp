#include "GameMode.hpp"
#include "input/InputSelection.hpp"

namespace th105 {

GameMode g_game_mode;
MatchSetup g_match_setup;
int g_match_identifier_source;
unsigned g_session_setup_option;
CNetworkBase *g_network_session;

GameMode get_game_mode()
{
    return g_game_mode;
}

MatchSetup *get_match_setup()
{
    return &g_match_setup;
}

unsigned get_session_setup_option()
{
    return g_session_setup_option;
}

void set_session_setup_option(unsigned value)
{
    g_session_setup_option = value;
}

CNetworkBase *get_network_session()
{
    return g_network_session;
}

} // namespace th105
