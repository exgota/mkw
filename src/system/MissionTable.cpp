#include <system/MissionTable.hpp>

#include <host_system/SystemManager.hpp>

namespace System {

void MissionTable::load(EGG::Heap* heap) {
  mFile = reinterpret_cast<MissionFile*>(SystemManager::ripFromDisc(
      "/Race/MissionRun/mission_single.kmt",
      heap, true, nullptr));
}

} // namespace System
