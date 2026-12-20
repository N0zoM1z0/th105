#include "config/ScoreData.hpp"
#include "battle/GameMode.hpp"
#include "input/InputSelection.hpp"
#include <cstring>
#ifndef TH105_ARCHIVE_READER_ELSEWHERE
#include "assets/CaseInsensitivePathHash.cpp"
#endif

namespace th105 {

unsigned __cdecl case_insensitive_crc32(const unsigned char *, int);

// Current score/profile runtime prefix used by the music-selection menus.  The
// checked std::set at +0x44 is independently fixed by the current 105-byte
// std::_Tree::find COMDAT and its caller at 0x0042D880.

bool ScoreData::contains_bgm_path(const char *path)
{
    unsigned key = case_insensitive_crc32(
        reinterpret_cast<const unsigned char *>(path),
        static_cast<int>(std::strlen(path)));
    return music_paths.find(key) != music_paths.end();
}

void ScoreData::publish_bgm_path(const char *path)
{
    if (get_session_setup_option() != SESSION_REPLAY_PLAYBACK && get_network_session() == 0) {
        unsigned key = case_insensitive_crc32(
            reinterpret_cast<const unsigned char *>(path),
            static_cast<int>(std::strlen(path)));
        music_paths.insert(key);
    }
}

} // namespace th105
