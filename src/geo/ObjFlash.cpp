// Camera flashes of an audience. They start when a kart does a trick or reaches a certain part of the course.

#include "geo/obj/ObjectEffect.hpp"
#include "kart/KartState.hpp"

extern "C" {
int strcmp(const char* a, const char* b);
/// The sound trigger manager, which knows the part of the course each player is in.
extern void* lbl_1_bss_51C8;
BOOL AudioSoundTriggerMgr_isAPlayerOnVariant(void* triggers, u8 variant);
}


class ObjFlash : public ObjectEffect {
public:
  enum Trigger { TRIGGER_TRICK, TRIGGER_COURSE_PART, TRIGGER_NONE };

  ObjFlash(const System::MapdataGeoObj& gobj, u32 unused);
  ~ObjFlash() override {}

  void onStart() override;
  void update() override;

  EGG::Effect* mEffect; // 0xb0
  u32 _b4;
  s32 mTrigger; // 0xb8
};
static_assert(sizeof(ObjFlash) == 0xbc);

ObjFlash::ObjFlash(const System::MapdataGeoObj& gobj, u32 unused)
    : ObjectEffect(gobj, "\x83\x74\x83\x89\x83\x62\x83\x56\x83\x85L") {
  0.0f; // left over from a header function
  1.0f;
  mTrigger = TRIGGER_NONE;
  if (strcmp(getName(), "Flash_L") == 0) {
    mEffect = new EGG::Effect("rk_flashBeginner", 0);
    mTrigger = TRIGGER_COURSE_PART;
  } else if (strcmp(getName(), "Flash_B") == 0) {
    mEffect = new EGG::Effect("rk_flashBCross", 0);
    mTrigger = TRIGGER_COURSE_PART;
  } else if (strcmp(getName(), "Flash_S") == 0 && gobj.getSetting(0) == 0) {
    mEffect = new EGG::Effect("rk_flashSkate_A", 0);
    mTrigger = TRIGGER_TRICK;
  } else if (strcmp(getName(), "Flash_S") == 0 && gobj.getSetting(0) == 1) {
    mEffect = new EGG::Effect("rk_flashSkate_B", 0);
    mTrigger = TRIGGER_TRICK;
  } else if (strcmp(getName(), "Flash_M") == 0) {
    mEffect = new EGG::Effect("rk_flash64mario", 0);
    mTrigger = TRIGGER_COURSE_PART;
  } else if (strcmp(getName(), "Flash_W") == 0 && gobj.getSetting(0) == 0) {
    mEffect = new EGG::Effect("rk_flashWaluigi_A", 0);
    if (System::RaceConfig::spInstance->mRaceScenario.mHudCount == 1) {
      mTrigger = TRIGGER_TRICK;
    }
  } else if (strcmp(getName(), "Flash_W") == 0 && gobj.getSetting(0) == 1) {
    mEffect = new EGG::Effect("rk_flashWaluigi_B", 0);
    if (System::RaceConfig::spInstance->mRaceScenario.mHudCount == 1) {
      mTrigger = TRIGGER_TRICK;
    }
  } else if (strcmp(getName(), "Flash_W") == 0 && gobj.getSetting(0) == 2) {
    mEffect = new EGG::Effect("rk_flashWaluigi_C", 0);
    if (System::RaceConfig::spInstance->mRaceScenario.mHudCount == 1) {
      mTrigger = TRIGGER_TRICK;
    }
  }
}

void ObjFlash::onStart() {}

void ObjFlash::update() {
  bool active = false;
  bool hidden = isHiddenOnAllScreens(this);

  if (mTrigger == TRIGGER_TRICK) {
    for (int i = 0; i < Kart::KartObjectManager::spInstance->getCount(); i++) {
      Kart::KartObjectProxy* kart = Kart::KartObjectManager::spInstance->getObject(i);
      Kart::KartState* state = kart->kartState();
      bool inTrick = state->on(Kart::KART_FLAG_ZIPPER_TRICK) || state->on(Kart::KART_FLAG_TRICK_ROT);
      if (inTrick && kart->isLocal()) {
        active = true;
      }
    }
  } else if (mTrigger == TRIGGER_COURSE_PART) {
    switch (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId) {
    case System::LUIGI_CIRCUIT:
      if (AudioSoundTriggerMgr_isAPlayerOnVariant(lbl_1_bss_51C8, 2) || AudioSoundTriggerMgr_isAPlayerOnVariant(lbl_1_bss_51C8, 3)) {
        active = true;
      }
      break;
    case System::DK_SUMMIT:
      if (AudioSoundTriggerMgr_isAPlayerOnVariant(lbl_1_bss_51C8, 2) || AudioSoundTriggerMgr_isAPlayerOnVariant(lbl_1_bss_51C8, 3)) {
        active = true;
      }
      break;
    case System::N64_MARIO_RACEWAY:
      if (AudioSoundTriggerMgr_isAPlayerOnVariant(lbl_1_bss_51C8, 1) || AudioSoundTriggerMgr_isAPlayerOnVariant(lbl_1_bss_51C8, 2)) {
        active = true;
      }
      break;
    }
  }

  if (active && !hidden) {
    mEffect->create();
    mEffect->setMtx(&getTransform());
  } else {
    mEffect->fade();
  }
  if (mEffect->isAlive()) {
    mEffect->calc();
  }
}
