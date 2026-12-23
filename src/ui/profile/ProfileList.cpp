#include "ui/replay/FileList.hpp"
#include "ui/profile/CreateDefaultProfileForList.hpp"
#include "ui/profile/ProfileUiStorage.hpp"

extern template __declspec(noinline) std::string &std::string::assign(const char *, std::size_t);

namespace th105 {

CProfileList::CProfileList()
{
    search_pattern.assign(profile_file_pattern, 13);
    label_byte_limit = 24;
}

void CProfileList::populate()
{
    CFileList::populate();
    if (rows.size() == 0) {
        create_default_profile_for_list();
        CFileList::populate();
    }
}

} // namespace th105
