// Waving flag. It has no animation: 23 models, each with its own shape, take turns.

#include "geo/ObjectCollidable.hpp"

extern "C" int snprintf(char* buffer, size_t size, const char* format, ...);


class ObjFlag : public ObjectCollidable {
public:
  enum { FRAME_COUNT = 23 };

  explicit ObjFlag(const System::MapdataGeoObj& gobj);
  ~ObjFlag() override;

  void onStart() override;
  void drawDebug() override;
  void update() override;
  u32 getPropertiesBitfield() override;
  void updateModelMatrix() override;
  void updateModelScale() override;

  ModelDirector** mModels; // 0xb0, one per frame; the first is the normal model
  s32 mFrame;              // 0xb4
};
static_assert(sizeof(ObjFlag) == 0xb8);

ObjFlag::ObjFlag(const System::MapdataGeoObj& gobj) : ObjectCollidable(gobj, "\x8a\xf8"), mFrame(0) {
  0.0f; // left over from a header function
  mModels = new ModelDirector*[FRAME_COUNT];
  nw4r::g3d::ResFile file;
  ModelDirector::bindResFile(file, 1, "flag.brres");
  for (int i = 1; i < FRAME_COUNT; i++) {
    char name[0x10];
    snprintf(name, sizeof(name), "flag%d", i);
    mModels[i] = new ModelDirector(0, 0);
    mModels[i]->load(name, file, nullptr);
  }
}

ObjFlag::~ObjFlag() {}

void ObjFlag::onStart() {
  mFrame = 0;
  mModels[0] = mModel;
  for (int i = 0; i < FRAME_COUNT; i++) {
    mModels[i]->setVisible(false);
  }
}

void ObjFlag::updateModelMatrix() {
  for (int i = 0; i < FRAME_COUNT; i++) {
    if (mModels[i]) {
      mModels[i]->setMtx(getTransform());
    }
  }
}

void ObjFlag::updateModelScale() {
  for (int i = 0; i < FRAME_COUNT; i++) {
    if (mModels[i]) {
      mModels[i]->setScale(mScale);
    }
  }
}

void ObjFlag::drawDebug() {}

void ObjFlag::update() {
  if (mFrame == 0) {
    mModels[0]->setVisible(true);
    mModels[FRAME_COUNT - 1]->setVisible(false);
  } else {
    mModels[mFrame]->setVisible(true);
    s32 previous = mFrame - 1;
    mModels[previous]->setVisible(false);
  }
  mFrame++;
  if (mFrame == FRAME_COUNT) {
    mFrame = 0;
  }
}

u32 ObjFlag::getPropertiesBitfield() { return PROPERTY_UPDATE | PROPERTY_DEBUG_DRAW; }
