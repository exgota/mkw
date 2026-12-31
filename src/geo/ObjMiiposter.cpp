// Poster with the faces of nine Miis.

#include "geo/obj/MiiTexture.hpp"

class ObjMiiposter : public ObjectCollidable {
public:
  explicit ObjMiiposter(const System::MapdataGeoObj& gobj);
  void onStart() override;
  void loadModels() override;
  ~ObjMiiposter() override {}
  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE; }

  u32 _b0;
};
static_assert(sizeof(ObjMiiposter) == 0xb4);

ObjMiiposter::ObjMiiposter(const System::MapdataGeoObj& gobj) : ObjectCollidable(gobj) {}

void ObjMiiposter::onStart() { _b0 = 0; }

void ObjMiiposter::loadModels() {
  Object::loadModels();

  u32 size = 192 * 192 * 2;
  void* image = new (getGameScene()->mObjectHeap, 32) u8[size];
  memset(image, 0, size);
  GXTexObj texture;
  initTexture(&texture, image, 192, 192, true);
  System::MiiRandomParam* params = getMiiRandomParam();
  params->init(100, true, true, false, false, RFLSex_All, false);

  lbl_1_bss_5710->setMiiSize(64, 64);
  MiiRenderParams render;
  render.mTexture = &texture;
  render.mParams = params;
  render._08 = 0;
  render.mLights = 0;
  render.mColumns = 3;
  render.mRows = 3;
  lbl_1_bss_5710->render(render);
  mModel->replaceTexture("Mii_Faces_dummy", &texture);
}
