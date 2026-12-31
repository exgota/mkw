#include <host_system/RKScene.hpp>
#include <system/SceneCreatorDynamic.hpp>

extern "C" {
EGG::Scene* InitScene_construct(void* self);
EGG::Scene* MenuScene_construct(void* self);
EGG::Scene* RaceScene_construct(void* self);
EGG::Scene* GlobeScene_construct(void* self);
EGG::Scene* fn_1_433D4(void* self);
}

extern "C" EGG::SceneCreator* GameSceneCreator_createInstance() {
  static System::SceneCreatorDynamic sInstance;
  return &sInstance;
}

namespace System {

EGG::Scene* SceneCreatorDynamic::create(int id) {
  void* p;
  switch (id) {
  case RK_SCENE_ID_GAME_START:
    p = ::operator new(0xcb8);
    if (p)
      return InitScene_construct(p);
    return static_cast<EGG::Scene*>(p);
  case RK_SCENE_ID_MAIN_MENU:
    p = ::operator new(0x254c);
    if (p)
      return MenuScene_construct(p);
    return static_cast<EGG::Scene*>(p);
  case RK_SCENE_ID_RACE:
    p = ::operator new(0x256c);
    if (p)
      return RaceScene_construct(p);
    return static_cast<EGG::Scene*>(p);
  case RK_SCENE_ID_MULTI:
    p = ::operator new(0x254c);
    if (p)
      return GlobeScene_construct(p);
    return static_cast<EGG::Scene*>(p);
  case RK_SCENE_ID_FLAG_OPEN:
    p = ::operator new(0x254c);
    if (p)
      return fn_1_433D4(p);
    return static_cast<EGG::Scene*>(p);
  default:
    return nullptr;
  }
}

void SceneCreatorDynamic::destroy(int id) {}

} // namespace System
