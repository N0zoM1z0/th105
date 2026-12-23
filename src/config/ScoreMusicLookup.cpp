#include "config/ScoreData.hpp"
#include "battle/GameMode.hpp"
#include "input/InputSelection.hpp"
#include <cstring>
#include "assets/CaseInsensitivePathHash.hpp"
#ifndef TH105_ARCHIVE_READER_ELSEWHERE
#include "assets/CaseInsensitivePathHash.cpp"
#endif

namespace th105 {

// The score and profile fields the music menus read; a std::set is at +0x44.

bool ScoreData::contains_bgm_path(const char *path)
{
    unsigned key =
        case_insensitive_crc32(reinterpret_cast<const unsigned char *>(path), std::strlen(path));
    return music_paths.find(key) != music_paths.end();
}

void ScoreData::publish_bgm_path(const char *path)
{
    if (get_session_setup_option() != SESSION_REPLAY_PLAYBACK && get_network_session() == 0) {
        unsigned key = case_insensitive_crc32(reinterpret_cast<const unsigned char *>(path),
                                              std::strlen(path));
        music_paths.insert(key);
    }
}

} // namespace th105
