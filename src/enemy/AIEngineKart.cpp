// The engine of a racer in a kart.
#pragma legacy_struct_alignment off
#include "enemy/AI.hpp"
#include "enemy/AIControl.hpp"
#include "enemy/AIEngine.hpp"
#include "enemy/AITrickHandler.hpp"

namespace Enemy {

/// The part of the block line that the engine uses.
struct AIBlockLine {
  void enable() { mIsEnabled = true; }

  u8 _00[0xbc];
  bool mIsEnabled; // 0xbc
};

AIEngineKart::AIEngineKart(const AI& ai) : AIEngine(ai) { mpTrickHandler = new AITrickHandler(mpInfo); }

AIEngineKart::~AIEngineKart() {}

void AIEngineKart::init() {
  AIEngine::init();
  if (mpControl->getAIBlockLine()) {
    static_cast<AIBlockLine*>(mpControl->getAIBlockLine())->enable();
  }
}

void AIEngineKart::update(const System::MapdataEnemyPathAccessor* accessor) { AIEngine::update(accessor); }

void AIEngineKart::onOutOfBounds(const System::MapdataJugemPoint& point) { AIEngine::onOutOfBounds(point); }

void AIEngineKart::stateInitRunCPU() { AIEngine::stateInitRunCPU(); }

void AIEngineKart::stateRunCPU() { AIEngine::stateRunCPU(); }

} // namespace Enemy
