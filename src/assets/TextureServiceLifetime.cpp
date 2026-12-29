#include "ui/scene/Title.hpp"

namespace th105 {

TitleResourceManager g_title_resource_manager;
typedef char TitleResourceManagerSize[sizeof(TitleResourceManager) == 0x84 ? 1 : -1];
typedef char
    TitleResourceManagerCache[offsetof(TitleResourceManager, cached_handles) == 0x64 ? 1 : -1];

} // namespace th105
