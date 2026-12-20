// Actual member destruction uses the independently exact-backed IColor/CNumber lifetimes.
#include "MenuConnect.hpp"
#include "ui/design/CNumberLifetime.hpp"
#include "ui/connect/MenuConnectStateRuntime.hpp"
#include "ui/scene/Title.hpp"
#include "ui/profile/ProfileUiInfrastructure.hpp"
#include "ui/replay/FileList.hpp"
#include "config/GameConfig.hpp"
#include "input/InputSelection.hpp"
#include <deque>
#include <string>
namespace th105 {

CMenuConnect::~CMenuConnect()
{
    g_profile_ui_files.shutdown();
    g_title_resource_manager.release_title_resource_handle(glyph_texture);
    g_title_resource_manager.release_title_resource_handle(list_texture);
    design.virtual_cleanup();
}
}
