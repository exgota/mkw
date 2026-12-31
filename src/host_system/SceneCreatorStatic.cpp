#pragma explicit_zero_data on
extern "C" {
void ModuleSlots_destroy(...);
void ModuleLinker_destroy(...);
void* lbl_80270CB8[3] __attribute__((aligned(8))) = {0, 0, (void*)ModuleLinker_destroy};
void* lbl_80270CC4[3] = {0, 0, (void*)ModuleSlots_destroy};
}
#pragma explicit_zero_data reset

#include "SceneCreatorStatic.hpp"

#include <host_system/RKScene.hpp>
#include <rvl/os/osError.h>

namespace System {

EGG::Scene* SceneCreatorStatic::create(int scene_id) {
  switch (scene_id) {
  case RK_SCENE_ID_BOOTSTRAP:
    return new BootStrapScene;
    break;
  default:
    OSPanic("SceneCreatorStatic.cpp", 39, "Undefined Scene.");
    break;
  }

  return nullptr;
}

void SceneCreatorStatic::destroy(int scene_id) {
  switch (scene_id) {
  case RK_SCENE_ID_BOOTSTRAP:
    break;
  default:
    OSPanic("SceneCreatorStatic.cpp", 53, "Undefined Scene");
    break;
  }
}

} // namespace System
