#include "ScoreData.hpp"
#include "config/ScoreData.hpp"

namespace th105 {

ScoreData *get_score_data()
{
    return &g_score_data;
}

} // namespace th105
