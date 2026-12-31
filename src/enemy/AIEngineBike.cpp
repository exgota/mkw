// The engine of a racer on a bike.
#pragma legacy_struct_alignment off
#include "enemy/AI.hpp"
#include "enemy/AIEngine.hpp"
#include "enemy/AITrickHandler.hpp"

namespace Enemy {

AIEngineBike::AIEngineBike(const AI& ai) : AIEngine(ai) {
  if (FUN_80739880()) {
    mpTrickHandler = new AITrickHandlerBikeUnused(mpInfo);
  } else {
    mpTrickHandler = new AITrickHandlerBike(mpInfo);
  }
}

AIEngineBike::~AIEngineBike() {}

void AIEngineBike::init() { AIEngine::init(); }

void AIEngineBike::update(const System::MapdataEnemyPathAccessor* accessor) { AIEngine::update(accessor); }

void AIEngineBike::onOutOfBounds(const System::MapdataJugemPoint& point) { AIEngine::onOutOfBounds(point); }

void AIEngineBike::stateInitRunCPU() { AIEngine::stateInitRunCPU(); }

void AIEngineBike::stateRunCPU() { AIEngine::stateRunCPU(); }

} // namespace Enemy
