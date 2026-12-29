#include "PlayerSlotRecord.hpp"
#include "ui/profile/CreateDefaultProfileForList.hpp"

namespace th105 {

void __cdecl create_default_profile_for_list()
{
    PlayerSlotRecord profile;
    if (!profile.load_profile("Profile1P.dat")) {
        profile.initialize_defaults();
        profile.save_to_profile("Profile1P.dat");
    }
    if (!profile.load_profile("Profile2P.dat")) {
        profile.initialize_defaults();
        profile.save_to_profile("Profile2P.dat");
    }
}

} // namespace th105
