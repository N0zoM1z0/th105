#include "GameConfig.hpp"
#include "config/GameConfig.hpp"

namespace th105 {

GameConfig *get_game_config()
{
    return &g_game_config;
}

} // namespace th105
