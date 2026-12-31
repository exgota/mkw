#include "geo/course/ObjScreen.hpp"

#include "field/CourseModel.hpp"
#include "host_system/RKSystem.hpp"
#include "model/ModelDirector.hpp"
#include "model/ScnMgr.hpp"
#include "model/TextureHolder.hpp"
#include "system/RaceConfig.hpp"

#include <rvl/gx.h>

extern "C" {
int strcmp(const char* a, const char* b);
int snprintf(char* buffer, size_t size, const char* format, ...);
}

TextureHolder* ObjScreen::sTexture;
s32 ObjScreen::sCount;

static inline u32 getFrameBufferWidth() {
  return System::RKSystem::spInstance->mVideo->getRenderModeObj()->fb_width;
}

static inline u32 getFrameBufferHeight() {
  return System::RKSystem::spInstance->mVideo->getRenderModeObj()->efb_height;
}

ObjScreen::ObjScreen(const System::MapdataGeoObj& gobj) : ObjectCollidable(gobj) {
  if (sCount == 0) {
    u32 format = 6; // GX_TF_RGBA8
    if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId ==
        System::FUNKY_STADIUM) {
      format = 5; // GX_TF_RGB5A3
    }
    sTexture = new TextureHolder(getFrameBufferWidth() / 2, getFrameBufferHeight() / 2, format,
                                 nullptr);
  }
  sCount++;
}

ObjScreen::~ObjScreen() {
  if (--sCount == 0) {
    delete sTexture;
    sTexture = nullptr;
  }
}

void ObjScreen::loadModels() {
  if (System::RaceConfig::spInstance->mRaceScenario.mHudCount == 1) {
    if (strcmp(getBrresName(), "-") != 0) {
      char path[0x20];
      snprintf(path, sizeof(path), "%s.brres", getBrresName());
      ModelDirector::bindResFile(mResFile, 1, path, Field::CourseModel::spInstance->getCourseRes());
      mModel = new ModelDirector(getDrawPriority(), getClipInfo(), 0);
      mModel->load(getSubFileName(), mResFile, nullptr);

      ScnMgr::sInstance[0]->mScreenTexture = sTexture;
      mModel->replaceTexture("wl_screen1", sTexture->getTextureObject());
      if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mModeFlags &
          System::RaceConfig::Settings::MODE_FLAG_MIRROR) {
        setScaleX(-mScale.x);
      }
    }
  } else {
    Object::loadModels();
  }
}

void ObjScreen::onStart() {}

void ObjScreen::update() {}
