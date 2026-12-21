#include "PlayerSlotRecord.hpp"

namespace th105 {

bool PlayerSlotRecord::reload_profile()
{
    std::string path(profile_filename);
    return load_profile(path.c_str());
}

} // namespace th105
