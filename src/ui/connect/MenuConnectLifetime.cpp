// Actual member destruction uses the independently exact-backed IColor/CNumber lifetimes.
#include "MenuConnect.hpp"
#include "ui/design/CNumberLifetime.hpp"
#include "ui/connect/MenuConnectStateRuntime.hpp"
#include "ui/scene/Title.hpp"
#include "config/GameConfig.hpp"
#include "input/InputSelection.hpp"
#include <deque>
#include <string>
namespace th105 {

// Pointer-only view of the existing global; no storage is constructed here.
struct ConnectProfileListView { void shutdown(); };
extern ConnectProfileListView g_connect_profile_list;
CMenuConnect::~CMenuConnect()
{
    g_connect_profile_list.shutdown();
    g_title_resource_manager.release_title_resource_handle(texture_060);
    g_title_resource_manager.release_title_resource_handle(texture_2fc);
    design.virtual_cleanup();
}
}
