#include "ProfileMenu.hpp"
#include "ProfileMenuControllerRuntime.hpp"
#include "ui/scene/Title.hpp"

#include <cstring>

extern template std::string &std::string::assign(const char *, std::size_t);

namespace th105 {

void ProfileEditor168::read_profile_name(std::string *output)
{
    char *text = g_profile_menu_controller.take_primary_text();
    output->assign(text, std::strlen(text));
}

void ProfileEditor168::shutdown()
{
    g_title_resource_manager.release_title_resource_handle(texture_primary);
    g_title_resource_manager.release_title_resource_handle(texture_secondary);
}

} // namespace th105

namespace th105 {

ProfileEditor168::~ProfileEditor168()
{
}

} // namespace th105
