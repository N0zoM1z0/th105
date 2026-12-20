#pragma once

struct IScene;

// The WinMain allocation uses the global types recorded in native RTTI.
struct ISceneManager {
    virtual void initialize() = 0;
    virtual void shutdown() = 0;
    virtual void update() = 0;
    virtual unsigned char render() = 0;
    virtual IScene *create_scene(int scene) = 0;
};

class CSceneManager : public ISceneManager {
public:
    virtual void initialize();
    virtual void shutdown();
    virtual void update();
    virtual unsigned char render();
    virtual IScene *create_scene(int scene);
};

namespace th105 {
using ::ISceneManager;
using ::CSceneManager;

typedef char SceneManagerInterfaceSize[sizeof(ISceneManager) == 4 ? 1 : -1];
typedef char SceneManagerAllocationSize[sizeof(CSceneManager) == 4 ? 1 : -1];

} // namespace th105
