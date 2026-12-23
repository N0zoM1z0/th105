#include "ProfileMenuController.hpp"

namespace th105 {

extern "C" {
ProfileMenuController g_profile_menu_controller;
}

namespace {

struct ProfileMenuControllerStartup {
    ProfileMenuControllerStartup() { initialize_profile_menu_controller(); }
};

ProfileMenuControllerStartup profile_menu_controller_startup;

} // namespace
} // namespace th105
