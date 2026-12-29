#include "FileList.hpp"
#include "ui/scene/Title.hpp"
#include "platform/SystemUtilities.hpp"

#include <stddef.h>
#include <string.h>
#include <windows.h>

namespace th105 {

CFileList::CFileList() : label_byte_limit(0), label_suffix_bytes(4), browse_subdirectories(0)
{
    typedef char FileListLayout[offsetof(CFileList, directory_flags) == 0x18 &&
                                        offsetof(CFileList, search_pattern) == 0x54 &&
                                        offsetof(CFileList, root_directory) == 0x70 &&
                                        offsetof(CFileList, browse_directory) == 0x8C &&
                                        offsetof(CFileList, label_byte_limit) == 0xA8 &&
                                        offsetof(CFileList, label_suffix_bytes) == 0xAC &&
                                        offsetof(CFileList, browse_subdirectories) == 0xB0
                                    ? 1
                                    : -1];
}

CFileList::~CFileList()
{
}

int CFileList::item_count() const
{
    return rows.size();
}

void CFileList::render_item(float x, float y, unsigned int index)
{
    if (index >= rows.size())
        return;
    render_items[index >> 4].render(x, y, 0, index & 15);
}

bool CFileList::contains(const std::string *value) const
{
    for (std::deque<std::string>::const_iterator it = rows.begin(); it != rows.end(); ++it) {
        if (_stricmp(it->c_str(), value->c_str()) == 0)
            return true;
    }
    return false;
}

void CFileList::shutdown()
{
    for (unsigned int i = 0; i < handles.size(); ++i)
        g_title_resource_manager.release_title_resource_handle(handles[i]);
    render_items.clear();
    rows.clear();
    handles.clear();
}

void CFileList::trim_item_text(std::string *value)
{
    if (label_suffix_bytes != 0)
        value->erase(value->size() - label_suffix_bytes, label_suffix_bytes);

    if (label_byte_limit != 0) {
        unsigned int position = 0;
        while (position < value->size()) {
            position += g_module_path_text.extra_bytes((*value)[position]) + 1;
            if (position >= label_byte_limit)
                value->erase(position, value->size() - position);
        }
    }
}

unsigned int CFileList::format_item(std::string *output, std::deque<std::string>::iterator current)
{
    std::string value = *current;
    trim_item_text(&value);
    output->append(value, 0, -1);
    return value.size();
}

int CFileList::find_row(const std::string *value) const
{
    std::deque<std::string>::const_iterator current = rows.begin();
    for (; current != rows.end(); ++current) {
        if (_stricmp(current->c_str(), value->c_str()) == 0)
            return current - rows.begin();
    }
    return -1;
}

std::string *CFileList::row_at(unsigned int index)
{
    if (index >= rows.size())
        return 0;
    return &rows[index];
}

unsigned char CFileList::row_is_directory(unsigned int index)
{
    if (index >= directory_flags.size())
        return 0;
    return directory_flags[index];
}

void CFileList::enter_directory(unsigned int index)
{
    if (index < rows.size() && directory_flags[index])
        browse_directory.append("/" + rows[index]);
}

void CFileList::populate()
{
    rows.clear();
    directory_flags.clear();

    WIN32_FIND_DATAA find_data;
    if (browse_subdirectories) {
        std::string pattern;
        pattern = browse_directory + "/*";
        HANDLE find = FindFirstFileA(pattern.c_str(), &find_data);
        if (find != INVALID_HANDLE_VALUE) {
            do {
                if ((find_data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0 &&
                    strcmp(find_data.cFileName, ".") != 0 &&
                    strcmp(find_data.cFileName, "..") != 0) {
                    unsigned char directory = 1;
                    directory_flags.push_back(directory);
                    rows.push_back(std::string(find_data.cFileName));
                }
            } while (FindNextFileA(find, &find_data));
            FindClose(find);
        }

        pattern = browse_directory + "/" + search_pattern;
        find = FindFirstFileA(pattern.c_str(), &find_data);
        if (find != INVALID_HANDLE_VALUE) {
            do {
                if ((find_data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == 0) {
                    unsigned char directory = 0;
                    directory_flags.push_back(directory);
                    rows.push_back(std::string(find_data.cFileName));
                }
            } while (FindNextFileA(find, &find_data));
        }
        FindClose(find);
    } else {
        const char *pattern = search_pattern.c_str();
        HANDLE find = FindFirstFileA(pattern, &find_data);
        if (find == INVALID_HANDLE_VALUE)
            return;
        do {
            if ((find_data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == 0)
                rows.push_back(std::string(find_data.cFileName));
        } while (FindNextFileA(find, &find_data));
        FindClose(find);
    }

    finalize();
}

} // namespace th105
