#include "SceneTransitionState.hpp"
#include "battle/GameMode.hpp"

namespace th105 {

extern "C" __declspec(dllimport) void *__stdcall CreateEventA(
    void *, int, int, const char *);
extern "C" __declspec(dllimport) unsigned __stdcall WaitForSingleObject(
    void *, unsigned);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *);

struct SceneLoadEventWait {
    void *handle;
    unsigned wait_ms;

    SceneLoadEventWait()
        : handle(CreateEventA(0, 0, 0, 0)), wait_ms(0x10)
    {
    }
    ~SceneLoadEventWait()
    {
        CloseHandle(handle);
    }
    void wait()
    {
        WaitForSingleObject(handle, wait_ms);
    }
};

extern "C" __declspec(dllimport) long __stdcall CoInitialize(void *);
extern "C" __declspec(dllimport) void __stdcall CoUninitialize();

void __cdecl load_indexed_event_wave_resources();
void __cdecl prepare_scene_resources_by_mode();
void __cdecl apply_story_match_setup(MatchSetup *setup);
void __cdecl initialize_story_slot_two();
void __cdecl reset_story_loading_runtime();

unsigned long __stdcall async_scene_load_worker(void *context);

unsigned char __cdecl start_async_engine_scene_load(int scene)
{
    SceneLoadEventWait event;
    while (g_async_scene_thread.is_running())
        event.wait();

    g_async_scene_load_request = scene;
    unsigned char started =
        g_async_scene_thread.start(async_scene_load_worker, 0);
    return started;
}


unsigned long __stdcall async_scene_load_worker(void *)
{
    if (CoInitialize(0) >= 0) {
        switch (g_async_scene_load_request) {
        case SceneLoadEventSounds:
            g_async_scene_thread.set_priority(0);
            load_indexed_event_wave_resources();
            break;
        case SceneLoadModeResources:
            g_async_scene_thread.set_priority(0);
            prepare_scene_resources_by_mode();
            break;
        case SceneLoadMatch:
            g_async_scene_thread.set_priority(0);
            apply_story_match_setup(&g_match_setup);
            break;
        case SceneLoadStoryOpponent:
            g_async_scene_thread.set_priority(0);
            initialize_story_slot_two();
            break;
        case SceneLoadBattleRelease:
            g_async_scene_thread.set_priority(-15);
            reset_story_loading_runtime();
            break;
        }
        CoUninitialize();
        g_async_scene_load_request = SceneLoadNone;
    }
    return 0;
}

} // namespace th105
