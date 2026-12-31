#define NW4R_UT_COLOR_NO_DESTRUCTOR

#include <ui/ctrl/Menu/CtrlMenuMachineGraph.hpp>

#include <system/ResourceManager.hpp>

namespace UI {

void getHudSlotColor(s32 hudSlotId, GXColorS10& first, GXColorS10& second);

NW4R_UT_RTTI_DEF_DERIVED(CtrlMenuMachineGraph, LayoutUIControl);

//! Every character, then a Mii of each weight class.
static const s32 CHARACTER_COUNT = 27;
static const s32 VEHICLE_COUNT = 36;

static inline const MachineStats* loadStats(const char* path) {
  return static_cast<const MachineStats*>(
      System::ResourceManager::getInstance()->getFile(2, path, nullptr));
}

const char* CtrlMenuMachineGraph::getTypeName() const {
  return "CtrlMenuMachineGraph";
}

void CtrlMenuMachineGraph::load(s32 statsCountPerKart, u32 hudSlotId,
                                BOOL isMultiplayer) {
  ControlLoader loader(this);
  loader.load("control",
              isMultiplayer ? "MachineAbilityNULL2" : "MachineAbilityNULL",
              "MachineAbilityNULL", nullptr);
  initControlGroup(statsCountPerKart);
  mAbilityArray = new MachineAbility[statsCountPerKart];
  const char* names[] = {"Speed", "Weight", "Accel",    "Handling",
                         "Drift", "Dirt",   "Miniturbo"};
  for (s32 i = 0; i < statsCountPerKart; i++) {
    addControl(i, &mAbilityArray[i]);
    ControlLoader abilityLoader(&mAbilityArray[i]);
    abilityLoader.load("control",
                       isMultiplayer ? "MachineAbility2" : "MachineAbility",
                       names[i], nullptr);
    mAbilityArray[i].mHudSlotId = hudSlotId;
  }
  const MachineStats* stats = loadStats("parameter/machine_para.bin");
  mCharacterStats = new const MachineStats*[CHARACTER_COUNT];
  for (s32 i = 0; i < CHARACTER_COUNT; i++, stats++) {
    mCharacterStats[i] = stats;
  }
  mVehicleStats = new const MachineStats*[VEHICLE_COUNT];
  for (s32 i = 0; i < VEHICLE_COUNT; i++, stats++) {
    mVehicleStats[i] = stats;
  }
  mStatsCountPerKart = statsCountPerKart;
}

void CtrlMenuMachineGraph::initSelf() {}

void CtrlMenuMachineGraph::showStats(s32 character, s32 vehicle) {
  s32 id = character;
  switch (character) {
  case 0x18 ... 0x1b:
    id = 0x18;
    break;
  case 0x1e ... 0x21:
    id = 0x19;
    break;
  case 0x24 ... 0x27:
    id = 0x1a;
    break;
  }
  s32 values[MachineStats::COUNT];
  for (s32 i = 0; i < MachineStats::COUNT; i++) {
    values[i] = mCharacterStats[id]->mValues[i];
    values[i] += mVehicleStats[vehicle]->mValues[i];
    if (i == 0) {
      values[i] += 5;
    }
    nw4r::math::VEC2 scale;
    scale.x = (values[i] + 5) / (30.0f + (i == 0 ? 5.0f : 0.0f));
    scale.y = 1.0f;
    mAbilityArray[i].mAbilityGraphPane->SetScale(scale);
  }
}

static inline s32 clampColor(s32 value) { return value < 0xff ? value : 0xff; }

void MachineAbility::initSelf() {
  mAbilityGraphPane = mLayout.getPaneByName("ability_graph");
  GXColorS10 first;
  GXColorS10 second;
  getHudSlotColor(mHudSlotId, first, second);
  GXColor color;
  color.r = clampColor(0.5f * (first.r + second.r));
  color.g = clampColor(0.5f * (first.g + second.g));
  color.b = clampColor(0.5f * (first.b + second.b));
  color.a = 0xff;
  for (u32 i = 1; i < 4; i++) {
    mAbilityGraphPane->SetVtxColor(i, color);
  }
  mAbilityGraphPane->SetVtxColor(0, nw4r::ut::Color(0xff, 0xff, 0xff, 0xff));
}

} // namespace UI
