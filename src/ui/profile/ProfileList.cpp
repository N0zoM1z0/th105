#include "ui/replay/FileList.hpp"

extern template __declspec(noinline) std::string &std::string::assign(const char *, std::size_t);

namespace th105 {

extern const char profile_file_pattern[];
void create_default_profile_for_list();

CProfileList::CProfileList()
{
    path_054.assign(profile_file_pattern, 13);
    field_a8 = 24;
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
