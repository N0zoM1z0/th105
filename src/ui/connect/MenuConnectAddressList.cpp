#ifndef TH105_ARCHIVE_READER_ELSEWHERE
#include "assets/FileReader.cpp"
#endif
#include "assets/FileReader.hpp"
#include "MenuConnect.hpp"
#include "ui/profile/ProfileUiFont.hpp"
#include "ui/scene/Title.hpp"
#include "ui/design/Tile.hpp"
#include "input/InputSelection.hpp"
#include "input/InputCluster.hpp"
#include <deque>
#include <string>
#include <cstring>
#include "ui/connect/MenuConnectText.hpp"

namespace th105 {
// address.txt: one "host:port" per line, at most 16.
bool CMenuConnect::load_address_list()
{
    g_title_resource_manager.release_title_resource_handle(list_texture);
    list_texture = 0;
    list_rows.clear();
    CFileReader file(connect_address_list_path);
    if (!file.is_open())
        return false;
    if (!file.size())
        return false;
    char *buffer = new char[file.size() + 1];
    buffer[file.size()] = 0;
    file.read(buffer, file.size());
    char delimiters[] = "\r\n";
    char *context;
    std::string text;
    char *token = strtok_s(buffer, delimiters, &context);
    if (!token)
        return false;
    text.append(token, std::strlen(token));
    text.append("<br>", 4);
    list_rows.push_back(token);
    int i = 1;
    while (token != 0 && i < 16) {
        token = strtok_s(0, delimiters, &context);
        if (!token)
            break;
        text.append(token, std::strlen(token));
        text.append("<br>", 4);
        list_rows.push_back(token);
        ++i;
    }
    delete[] buffer;
    list_texture = g_title_resource_manager
                       .create_text_texture(text.c_str(), &g_profile_ui_font, 256, 256, 0, 0)
                       .value;
    list_tile.set_texture(list_texture, 0, 0, 256, 16);
    list_cursor.bind_vertical(get_combined_menu_input(), list_rows.size(), 1);
    return true;
}
}
