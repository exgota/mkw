#include <egg/core/eggProcessMeter.hpp>
#include <egg/core/eggSystem.hpp>

extern "C" void callbackDrawSync__Q23EGG12ProcessMeterFUsStatic(u16 token) {
  EGG::BaseSystem::sSystem->getPerfView()->callbackDrawSync(token);
}
