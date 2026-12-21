#include "BgmPlayback.hpp"
#include "BgmService.hpp"
#include "config/ScoreData.hpp"
#include <cstring>
#include <string>

extern template std::string &std::string::assign(const char *, size_t);

namespace th105 {

std::string g_bgm_source_path;
extern int g_bgm_handle;

unsigned __cdecl case_insensitive_crc32(
    const unsigned char *bytes,
    int length);

unsigned int __cdecl current_bgm_path_key()
{
    return case_insensitive_crc32(
        reinterpret_cast<const unsigned char *>(g_bgm_source_path.c_str()),
        static_cast<int>(g_bgm_source_path.size()));
}

extern "C" void __cdecl load_bgm_source(const char *path)
{
    const char *source = path;
    if (source != 0) {
        g_bgm_source_path.assign(source, std::strlen(source));
        if (g_bgm_handle != 0)
            g_bgm_service.fade(g_bgm_handle, 1000, 0, true);
        g_bgm_handle = g_bgm_service.allocate_handle().value;
        BgmHandleResult handle;
        handle.value = g_bgm_handle;
        g_bgm_service.play(handle, source, false, 1.0f);
        g_score_data.publish_bgm_path(source);
    }
}

extern "C" void __cdecl play_bgm(const char *path)
{
    const char *source = path;
    if (source != 0) {
        g_bgm_source_path.assign(source, std::strlen(source));
        if (g_bgm_handle != 0)
            g_bgm_service.fade(g_bgm_handle, 1000, 0, true);
        g_bgm_handle = g_bgm_service.allocate_handle().value;
        BgmHandleResult handle;
        handle.value = g_bgm_handle;
        g_bgm_service.play(handle, source, true, 1.0f);
        g_bgm_service.schedule_or_start(g_bgm_handle, 500);
        g_score_data.publish_bgm_path(source);
        return;
    }
    g_bgm_service.schedule_or_start(g_bgm_handle, 0);
}

void __cdecl transition_bgm(const char *path, int duration_ms, bool handoff_playback)
{
    g_bgm_source_path.assign(path, std::strlen(path));
    g_bgm_service.fade(g_bgm_handle, duration_ms, duration_ms / 2, true);
    BgmHandleResult next = g_bgm_service.allocate_handle();
    g_bgm_service.play(next, path, true, 0.0f);
    if (handoff_playback)
        g_bgm_service.link_handles(next.value, g_bgm_handle);
    else
        g_bgm_service.schedule_or_start(next.value, 0);
    g_bgm_service.set_level(next.value, duration_ms, 1000, 1.0f);
    g_score_data.publish_bgm_path(path);
    g_bgm_handle = next.value;
}

} // namespace th105
