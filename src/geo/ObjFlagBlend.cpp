// Waving flag with a normal animation that fades into itself.

#include "geo/ObjectCollidable.hpp"
#include "model/AnmDirector.hpp"


class ObjFlagBlend : public ObjectCollidable {
public:
  explicit ObjFlagBlend(const System::MapdataGeoObj& gobj);
  ~ObjFlagBlend() override;

  void onStart() override;
  void drawDebug() override;
  void update() override;
  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE | PROPERTY_DEBUG_DRAW; }
  void loadAnimations() override;
  virtual u32 getAnimationCount() { return 1; }
};

ObjFlagBlend::ObjFlagBlend(const System::MapdataGeoObj& gobj) : ObjectCollidable(gobj, "\x83\x75\x83\x8c\x83\x93\x83\x68\x8a\xf8") {
  0.0f; // left over from a header function
}

inline void ObjFlagBlend::loadAnimations() {
  const char* names[1] = {"flagBlend"};
  AnmType types[1] = {ANM_TYPE_SHP};
  u8 blends[1] = {true};
  linkAnimations(names, types, 1, blends);
}

ObjFlagBlend::~ObjFlagBlend() {}

void ObjFlagBlend::onStart() {
  mModel->getAnmDirector()->play(0, 0.0f, 1.0f);
  mModel->getAnmDirector()->playBlend(0, true, 0.0f, 1.0f);
}

void ObjFlagBlend::drawDebug() {}

void ObjFlagBlend::update() {}
