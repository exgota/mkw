#pragma once

#include <egg/core/eggSceneManager.hpp>

namespace System {

class SceneCreatorDynamic : public EGG::SceneCreator {
public:
  EGG::Scene* create(int id) override;
  void destroy(int id) override;
};

} // namespace System
