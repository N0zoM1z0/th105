#include "assets/FileReader.hpp"
#include "GameConfig.hpp"

#include <deque>
#include <string>
#include <string.h>

namespace th105 {

unsigned char GameConfig::load_config()
{
    CFileReader reader("config.dat");
    if (!reader.is_open())
        return 0;

    unsigned version;
    reader.read(&version, 4);

    char buffer[1024];
    unsigned length;
    for (int i = 0; i < 2; ++i) {
        reader.read(&length, 4);
        memset(buffer, 0, 260);
        if (length != 0) {
            reader.read(buffer, length);
            profile_filenames[i].assign(buffer, strlen(buffer));
        }
    }

    reader.read(&server_port, 4);
    for (int i = 0; i < 4; ++i)
        reader.read(&remote_address[i], 2);
    reader.read(&remote_port, 4);

    unsigned count;
    reader.read(&count, 4);
    for (unsigned i = 0; i < count; ++i) {
        reader.read(&length, 4);
        unsigned read_length = length;
        if (read_length > 1024) {
            read_length = 1024;
            length = 1024;
        }

        memset(buffer, 0, sizeof(buffer));
        if (read_length != 0) {
            reader.read(buffer, read_length);
            connect_history.push_back(std::string(buffer));
        }
    }

    reader.read(&unused_option_first, 1);
    reader.read(&unused_option_second, 1);
    reader.read(&unused_option_third, 1);
    reader.read(&unused_option_value, 4);
    reader.read(&difficulty, 4);
    reader.read(&volume_bgm, 4);
    reader.read(&volume_se, 4);
    reader.read(&fullscreen, 1);
    reader.read(&auto_save_replay, 1);
    return 1;
}

} // namespace th105
