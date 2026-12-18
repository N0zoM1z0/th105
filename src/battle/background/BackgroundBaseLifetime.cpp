#include "battle/background/BackgroundBase.hpp"
#include "ui/scene/Title.hpp"

namespace th105 {

BackgroundBase::BackgroundBase()
    : handles_a(), sprites_a(), handles_b(), sprites_b()
{
    value_44 = value_48 = value_4c = value_50 = value_54 = value_58 = 0.0f;
}

BackgroundBase::~BackgroundBase()
{
    for (unsigned i = 0; i < handles_b.size(); ++i)
        g_title_resource_manager.release_title_resource_handle(handles_b[i].value);
    for (unsigned i = 0; i < handles_a.size(); ++i)
        g_title_resource_manager.release_title_resource_handle(handles_a[i].value);
}

} // namespace th105
