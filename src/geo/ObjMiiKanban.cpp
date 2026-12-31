// Billboard with the faces of four Miis. Blank when no local player drives as a Mii.

#include "geo/obj/MiiTexture.hpp"


class ObjMiiKanban : public ObjectCollidable {
public:
  explicit ObjMiiKanban(const System::MapdataGeoObj& gobj);
  ~ObjMiiKanban() override {}
  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE; }
  void onStart() override;
  void loadModels() override;

  u32 _b0;
};
static_assert(sizeof(ObjMiiKanban) == 0xb4);

ObjMiiKanban::ObjMiiKanban(const System::MapdataGeoObj& gobj) : ObjectCollidable(gobj) {}

void ObjMiiKanban::loadModels() {
  Object::loadModels();

  bool hasMii = false;
  for (int i = 0; i < Kart::KartObjectManager::spInstance->getCount(); i++) {
    if (Kart::KartObjectManager::spInstance->getObject(i)->isLocal() &&
        Kart::KartObjectManager::spInstance->getObject(i)->kartModel()->mMii) {
      hasMii = true;
      break;
    }
  }
  const System::RaceConfig::Scenario& race = System::RaceConfig::spInstance->mRaceScenario;
  if (race.mSettings.mGameMode == System::RaceConfig::Settings::GAMEMODE_CREDITS) {
    hasMii = true;
  }
  if (!hasMii) {
    return;
  }

  int width;
  int height;
  if (race.mHudCount > 1) {
    width = 256;
    height = 256;
  } else {
    width = 512;
    height = 512;
  }
  lbl_1_bss_5710->setMiiSize((u16)width / 2, (u16)height / 2);
  u32 size = (u16)width * 2 * height;
  void* image = new (getGameScene()->mObjectHeap, 32) u8[size];
  memset(image, 0, size);
  GXTexObj texture;
  initTexture(&texture, image, width, height, false);
  System::MiiRandomParam* params = getMiiRandomParam();
  params->init(100, true, true, true, false, RFLSex_All, false);

  lbl_1_bss_5710->setMiiSize((u16)width / 2, (u16)height / 2);
  MiiRenderParams render(30.0f);
  render.mTexture = &texture;
  render.mParams = params;
  render._08 = 1;
  render.mLights = 3;
  render.mColumns = 2;
  render.mRows = 2;
  if (lbl_1_bss_5710->render(render)) {
    mModel->replaceTexture("MiiKanban_LUIGI", &texture);
  }
}

void ObjMiiKanban::onStart() { _b0 = 0; }
