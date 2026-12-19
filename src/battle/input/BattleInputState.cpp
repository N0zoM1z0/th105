#include "input/ReplayStorage.hpp"

namespace th105 {

unsigned char ReplayStorageSlot::is_drained()
{
    return controls.size() == 0;
}

} // namespace th105
