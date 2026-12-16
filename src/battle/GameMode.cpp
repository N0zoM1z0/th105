#include "GameMode.hpp"

namespace th105 {

GameMode g_game_mode;
MatchSetup g_match_setup;
int g_match_identifier_source;

GameMode get_game_mode()
{
    return g_game_mode;
}

MatchSetup *get_match_setup()
{
    return &g_match_setup;
}

} // namespace th105
