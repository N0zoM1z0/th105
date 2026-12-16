#include "config/ScoreData.hpp"

namespace th105 {

typedef char ScoreDataExtent[sizeof(ScoreData) == 0x2d8 ? 1 : -1];

ScoreData::ScoreData()
{
    initialized_00 = 0;
}

ScoreData g_score_data;

} // namespace th105
