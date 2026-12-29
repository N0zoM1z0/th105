#include "FileList.hpp"

namespace th105 {

std::string *CFileList::current_directory()
{
    return &browse_directory;
}

} // namespace th105
