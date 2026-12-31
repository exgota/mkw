// An item box that slows down at each end of its rail.
#include "geo/ObjectCollidable.hpp"
#include <egg/math/eggMath.hpp>

struct ObjSinItembox : ObjectCollidable {
  enum State { Waiting, Moving };
  u8 itemBoxData[0x18];
  State mState;
  u32 unkCC;
  f32 mAmplitude;
  f32 mOffset;
  f32 mStep;
  f32 mAngle;
  s32 mDelay;

  static inline f32 radiansPerDegree() { return 0.017453292f; }
  void resetPhase() {
    mAngle = 90.0f;
    mOffset = mAmplitude * EGG::Math<float>::sin(mAngle * radiansPerDegree());
  }
};
static_assert(sizeof(ObjSinItembox) == 0xe4);

extern "C" {
extern void* lbl_1_data_1E300[];
void __ct__10ObjItemboxFRCQ26System13MapdataGeoObj(ObjSinItembox*, const System::MapdataGeoObj&);
void __dl__FPv(void*);
void update__10ObjItemboxFv(ObjSinItembox*);

ObjSinItembox* __ct__13ObjSinItemboxFRCQ26System13MapdataGeoObj(ObjSinItembox* self, const System::MapdataGeoObj& gobj) {
  __ct__10ObjItemboxFRCQ26System13MapdataGeoObj(self, gobj);
  *(void***)self = lbl_1_data_1E300;
  return self;
}

ObjSinItembox* ObjSin_ItemBox_destroy(ObjSinItembox* self, int release) {
  if (self && release > 0) __dl__FPv(self);
  return self;
}

void ObjSin_ItemBox_onStart(ObjSinItembox* self) {
  self->mRail->init(0.0f, 0);
  self->mState = ObjSinItembox::Waiting;
  self->mDelay = self->mGobj->getSetting(4);
  self->mAmplitude = self->mRail->getRailLength() / 2.0f;
  self->mStep = 360.0f / self->mGobj->getSetting(0);
  self->resetPhase();
  self->linkSound(0);
}

void fn_1_26CDB4(ObjSinItembox* self);

void ObjSin_ItemBox_update(ObjSinItembox* self) {
  update__10ObjItemboxFv(self);
  switch (self->mState) {
  case ObjSinItembox::Waiting:
    if (--self->mDelay < 0) self->mState = ObjSinItembox::Moving;
    break;
  case ObjSinItembox::Moving:
    fn_1_26CDB4(self);
    break;
  }
}

void fn_1_26CDB4(ObjSinItembox* self) {
  f32 previous = self->mOffset;
  self->mAngle += self->mStep;
  self->mOffset = self->mAmplitude * EGG::Math<float>::sin(self->mAngle * ObjSinItembox::radiansPerDegree());
  f32 delta = self->mOffset - previous;
  f32 speed = delta > 0.0f ? delta : -delta;
  self->mRail->setSpeed(speed);
  if (self->mRail->calc() == Field::RailInterpolator::STATUS_RAIL_END) {
    self->resetPhase();
  }
  const EGG::Vector3f& pos = self->mRail->getCurPos();
  self->setPosition(pos);
  self->setPositionY(self->mPosition.y + 180.0f);
}
u32 ObjSin_ItemBox_getPropertiesBitfield() { return 1; }
}

extern "C" {
void drawDebug__6ObjectFv();
void vf18__6ObjectFv();
void updateModel__6ObjectFv();
void init__16ObjectCollidableFv();
void getId__6ObjectCFv();
void getName__6ObjectCFv();
void getClipInfo__6ObjectCFv();
void getBrresName__6ObjectCFv();
void getSubFileName__6ObjectCFv();
void getLowModelName__6ObjectCFv();
void getShadowModelName__6ObjectCFv();
void loadModels__6ObjectFv();
void loadModels__6ObjectFP5Light();
void loadGraphics__6ObjectFP5Light();
void loadShadow__6ObjectFv();
void loadSound__6ObjectFv();
void loadClipInfo__6ObjectFv();
void loadAnimations__6ObjectFv();
void loadCollision__16ObjectCollidableFv();
void loadRoute__6ObjectFv();
void setVisible__6ObjectFb();
void updateModelMatrix__6ObjectFv();
void updateShadow__6ObjectFv();
void updateCollision__16ObjectCollidableFv();
void updateModelScale__6ObjectFv();
void updateShadowScale__6ObjectFv();
void getShadowListIdx__6ObjectFv();
void vf84__6ObjectFv();
void resizeEntity__6ObjectFff();
void removeEntity__6ObjectFv();
void disableCollision__6ObjectFv();
void enableCollision__6ObjectFv();
void getEntity__6ObjectCFv();
void getPosition__6ObjectFv();
void getCollisionDiameter__16ObjectCollidableCFv();
void hasRandomAnimations__6ObjectFv();
void isMat1Shp1__6ObjectFv();
void usesShadowMatrix__6ObjectFv();
void getDrawPriority__16ObjectCollidableCFv();
void getCollision__16ObjectCollidableCFv();
void beforeKartCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyR12KartReactionR14ObjectReaction();
void beforeItemCollision__16ObjectCollidableFPQ24Item7ItemObjR12ItemReactionR14ObjectReaction();
void onCollision__16ObjectCollidableFPQ24Kart15KartObjectProxy12KartReaction14ObjectReactionRQ23EGG8Vector3f();
void onItemCollision__16ObjectCollidableFPQ24Item7ItemObj12ItemReaction14ObjectReactionRQ23EGG8Vector3f();
void onNormalCollision__16ObjectCollidableFPQ24Kart15KartObjectProxy();
void onWallCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyRCQ23EGG8Vector3f();
void checkCollision__16ObjectCollidableFPQ25Field19ObjectCollisionBaseRQ23EGG8Vector3f();
void getCollisionTranslation__16ObjectCollidableCFv();
void isSolid__16ObjectCollidableCFv();
void registerManagedObject__16ObjectCollidableFv();
void initEntity__16ObjectCollidableFf();
void registerEntity__16ObjectCollidableFff();
void getSolidityCenter__16ObjectCollidableCFv();
void fn_1_26CAD4();
void fn_1_26C22C();
void fn_1_26C43C();
void fn_1_26C920();
void fn_1_26C8C4();
void fn_1_26C918();
void fn_1_26CA94();
void fn_1_26BFD0();
void fn_1_26C150();
void fn_1_26BF90();
void fn_1_26BE6C();
void fn_1_26BF3C();
void fn_1_26CA14();
void fn_1_26BC0C();
void fn_1_26BC14();
void fn_1_26C928();
void fn_1_26C940();
void fn_1_26C93C();
void fn_1_26C930();
void fn_1_26C938();
void fn_1_26C934();
void fn_1_26C92C();
void fn_1_26BB90();
void fn_1_26C948();
void fn_1_26C998();
void fn_1_26CA10();
void fn_1_26BC08();
void loadShadow__10ObjItemboxFv();
void updateModelMatrix__10ObjItemboxFv();
void updateShadow__10ObjItemboxFv();
void updateModelScale__10ObjItemboxFv();
void onCollision__10ObjItemboxFPQ24Kart15KartObjectProxy12KartReaction14ObjectReactionRQ23EGG8Vector3f();
void onNormalCollision__10ObjItemboxFPQ24Kart15KartObjectProxy();
void isSolid__10ObjItemboxCFv();
void IsActive__10ObjItemboxFv();
#pragma explicit_zero_data on
unsigned int lbl_1_data_1DF18[1] __attribute__((aligned(8))) = {0x43960000};
unsigned int lbl_1_data_1DF1C[1] = {0x3F000000};
unsigned int lbl_1_data_1DF20[1] = {0x447A0000};
unsigned int lbl_1_data_1DF24[1] = {0x3F99999A};
void* lbl_1_data_1DF28[60] = {0, 0, (void*)fn_1_26CAD4, (void*)fn_1_26C22C, (void*)drawDebug__6ObjectFv, (void*)fn_1_26C43C, (void*)vf18__6ObjectFv, (void*)updateModel__6ObjectFv, (void*)init__16ObjectCollidableFv, (void*)getId__6ObjectCFv, (void*)getName__6ObjectCFv, (void*)fn_1_26C920, (void*)getClipInfo__6ObjectCFv, (void*)getBrresName__6ObjectCFv, (void*)getSubFileName__6ObjectCFv, (void*)getLowModelName__6ObjectCFv, (void*)getShadowModelName__6ObjectCFv, (void*)loadModels__6ObjectFv, (void*)loadModels__6ObjectFP5Light, (void*)loadGraphics__6ObjectFP5Light, (void*)loadShadow__6ObjectFv, (void*)loadSound__6ObjectFv, (void*)loadClipInfo__6ObjectFv, (void*)fn_1_26C8C4, (void*)loadCollision__16ObjectCollidableFv, (void*)loadRoute__6ObjectFv, (void*)setVisible__6ObjectFb, (void*)updateModelMatrix__6ObjectFv, (void*)updateShadow__6ObjectFv, (void*)updateCollision__16ObjectCollidableFv, (void*)updateModelScale__6ObjectFv, (void*)updateShadowScale__6ObjectFv, (void*)getShadowListIdx__6ObjectFv, (void*)vf84__6ObjectFv, (void*)resizeEntity__6ObjectFff, (void*)removeEntity__6ObjectFv, (void*)disableCollision__6ObjectFv, (void*)enableCollision__6ObjectFv, (void*)getEntity__6ObjectCFv, (void*)getPosition__6ObjectFv, (void*)getCollisionDiameter__16ObjectCollidableCFv, (void*)hasRandomAnimations__6ObjectFv, (void*)isMat1Shp1__6ObjectFv, (void*)usesShadowMatrix__6ObjectFv, (void*)getDrawPriority__16ObjectCollidableCFv, (void*)getCollision__16ObjectCollidableCFv, (void*)beforeKartCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyR12KartReactionR14ObjectReaction, (void*)beforeItemCollision__16ObjectCollidableFPQ24Item7ItemObjR12ItemReactionR14ObjectReaction, (void*)onCollision__16ObjectCollidableFPQ24Kart15KartObjectProxy12KartReaction14ObjectReactionRQ23EGG8Vector3f, (void*)onItemCollision__16ObjectCollidableFPQ24Item7ItemObj12ItemReaction14ObjectReactionRQ23EGG8Vector3f, (void*)onNormalCollision__16ObjectCollidableFPQ24Kart15KartObjectProxy, (void*)onWallCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyRCQ23EGG8Vector3f, (void*)checkCollision__16ObjectCollidableFPQ25Field19ObjectCollisionBaseRQ23EGG8Vector3f, (void*)getCollisionTranslation__16ObjectCollidableCFv, (void*)isSolid__16ObjectCollidableCFv, (void*)registerManagedObject__16ObjectCollidableFv, (void*)initEntity__16ObjectCollidableFf, (void*)registerEntity__16ObjectCollidableFff, (void*)getSolidityCenter__16ObjectCollidableCFv, (void*)fn_1_26C918};
void* lbl_1_data_1E018[60] = {0, 0, (void*)fn_1_26CA94, (void*)fn_1_26BFD0, (void*)drawDebug__6ObjectFv, (void*)fn_1_26C150, (void*)vf18__6ObjectFv, (void*)updateModel__6ObjectFv, (void*)init__16ObjectCollidableFv, (void*)getId__6ObjectCFv, (void*)getName__6ObjectCFv, (void*)fn_1_26C920, (void*)getClipInfo__6ObjectCFv, (void*)getBrresName__6ObjectCFv, (void*)getSubFileName__6ObjectCFv, (void*)getLowModelName__6ObjectCFv, (void*)getShadowModelName__6ObjectCFv, (void*)loadModels__6ObjectFv, (void*)loadModels__6ObjectFP5Light, (void*)loadGraphics__6ObjectFP5Light, (void*)loadShadow__6ObjectFv, (void*)loadSound__6ObjectFv, (void*)loadClipInfo__6ObjectFv, (void*)fn_1_26C8C4, (void*)loadCollision__16ObjectCollidableFv, (void*)loadRoute__6ObjectFv, (void*)setVisible__6ObjectFb, (void*)updateModelMatrix__6ObjectFv, (void*)updateShadow__6ObjectFv, (void*)updateCollision__16ObjectCollidableFv, (void*)updateModelScale__6ObjectFv, (void*)updateShadowScale__6ObjectFv, (void*)getShadowListIdx__6ObjectFv, (void*)vf84__6ObjectFv, (void*)resizeEntity__6ObjectFff, (void*)removeEntity__6ObjectFv, (void*)disableCollision__6ObjectFv, (void*)enableCollision__6ObjectFv, (void*)getEntity__6ObjectCFv, (void*)getPosition__6ObjectFv, (void*)getCollisionDiameter__16ObjectCollidableCFv, (void*)hasRandomAnimations__6ObjectFv, (void*)isMat1Shp1__6ObjectFv, (void*)usesShadowMatrix__6ObjectFv, (void*)getDrawPriority__16ObjectCollidableCFv, (void*)getCollision__16ObjectCollidableCFv, (void*)beforeKartCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyR12KartReactionR14ObjectReaction, (void*)beforeItemCollision__16ObjectCollidableFPQ24Item7ItemObjR12ItemReactionR14ObjectReaction, (void*)onCollision__16ObjectCollidableFPQ24Kart15KartObjectProxy12KartReaction14ObjectReactionRQ23EGG8Vector3f, (void*)onItemCollision__16ObjectCollidableFPQ24Item7ItemObj12ItemReaction14ObjectReactionRQ23EGG8Vector3f, (void*)onNormalCollision__16ObjectCollidableFPQ24Kart15KartObjectProxy, (void*)onWallCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyRCQ23EGG8Vector3f, (void*)checkCollision__16ObjectCollidableFPQ25Field19ObjectCollisionBaseRQ23EGG8Vector3f, (void*)getCollisionTranslation__16ObjectCollidableCFv, (void*)isSolid__16ObjectCollidableCFv, (void*)registerManagedObject__16ObjectCollidableFv, (void*)initEntity__16ObjectCollidableFf, (void*)registerEntity__16ObjectCollidableFff, (void*)getSolidityCenter__16ObjectCollidableCFv, (void*)fn_1_26C918};
void* lbl_1_data_1E108[60] = {0, 0, (void*)fn_1_26BF90, (void*)fn_1_26BE6C, (void*)drawDebug__6ObjectFv, (void*)fn_1_26BF3C, (void*)vf18__6ObjectFv, (void*)updateModel__6ObjectFv, (void*)init__16ObjectCollidableFv, (void*)getId__6ObjectCFv, (void*)getName__6ObjectCFv, (void*)fn_1_26C920, (void*)getClipInfo__6ObjectCFv, (void*)getBrresName__6ObjectCFv, (void*)getSubFileName__6ObjectCFv, (void*)getLowModelName__6ObjectCFv, (void*)getShadowModelName__6ObjectCFv, (void*)loadModels__6ObjectFv, (void*)loadModels__6ObjectFP5Light, (void*)loadGraphics__6ObjectFP5Light, (void*)loadShadow__6ObjectFv, (void*)loadSound__6ObjectFv, (void*)loadClipInfo__6ObjectFv, (void*)fn_1_26C8C4, (void*)loadCollision__16ObjectCollidableFv, (void*)loadRoute__6ObjectFv, (void*)setVisible__6ObjectFb, (void*)updateModelMatrix__6ObjectFv, (void*)updateShadow__6ObjectFv, (void*)updateCollision__16ObjectCollidableFv, (void*)updateModelScale__6ObjectFv, (void*)updateShadowScale__6ObjectFv, (void*)getShadowListIdx__6ObjectFv, (void*)vf84__6ObjectFv, (void*)resizeEntity__6ObjectFff, (void*)removeEntity__6ObjectFv, (void*)disableCollision__6ObjectFv, (void*)enableCollision__6ObjectFv, (void*)getEntity__6ObjectCFv, (void*)getPosition__6ObjectFv, (void*)getCollisionDiameter__16ObjectCollidableCFv, (void*)hasRandomAnimations__6ObjectFv, (void*)isMat1Shp1__6ObjectFv, (void*)usesShadowMatrix__6ObjectFv, (void*)getDrawPriority__16ObjectCollidableCFv, (void*)getCollision__16ObjectCollidableCFv, (void*)beforeKartCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyR12KartReactionR14ObjectReaction, (void*)beforeItemCollision__16ObjectCollidableFPQ24Item7ItemObjR12ItemReactionR14ObjectReaction, (void*)onCollision__16ObjectCollidableFPQ24Kart15KartObjectProxy12KartReaction14ObjectReactionRQ23EGG8Vector3f, (void*)onItemCollision__16ObjectCollidableFPQ24Item7ItemObj12ItemReaction14ObjectReactionRQ23EGG8Vector3f, (void*)onNormalCollision__16ObjectCollidableFPQ24Kart15KartObjectProxy, (void*)onWallCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyRCQ23EGG8Vector3f, (void*)checkCollision__16ObjectCollidableFPQ25Field19ObjectCollisionBaseRQ23EGG8Vector3f, (void*)getCollisionTranslation__16ObjectCollidableCFv, (void*)isSolid__16ObjectCollidableCFv, (void*)registerManagedObject__16ObjectCollidableFv, (void*)initEntity__16ObjectCollidableFf, (void*)registerEntity__16ObjectCollidableFff, (void*)getSolidityCenter__16ObjectCollidableCFv, (void*)fn_1_26C918};
void* lbl_1_data_1E1F8[59] = {0, 0, (void*)fn_1_26CA14, (void*)fn_1_26BC0C, (void*)drawDebug__6ObjectFv, (void*)fn_1_26BC14, (void*)vf18__6ObjectFv, (void*)fn_1_26C928, (void*)init__16ObjectCollidableFv, (void*)getId__6ObjectCFv, (void*)getName__6ObjectCFv, (void*)fn_1_26C940, (void*)getClipInfo__6ObjectCFv, (void*)getBrresName__6ObjectCFv, (void*)getSubFileName__6ObjectCFv, (void*)getLowModelName__6ObjectCFv, (void*)getShadowModelName__6ObjectCFv, (void*)fn_1_26C93C, (void*)loadModels__6ObjectFP5Light, (void*)loadGraphics__6ObjectFP5Light, (void*)loadShadow__6ObjectFv, (void*)loadSound__6ObjectFv, (void*)fn_1_26C930, (void*)fn_1_26C938, (void*)fn_1_26C934, (void*)fn_1_26C92C, (void*)setVisible__6ObjectFb, (void*)updateModelMatrix__6ObjectFv, (void*)updateShadow__6ObjectFv, (void*)updateCollision__16ObjectCollidableFv, (void*)updateModelScale__6ObjectFv, (void*)updateShadowScale__6ObjectFv, (void*)getShadowListIdx__6ObjectFv, (void*)vf84__6ObjectFv, (void*)resizeEntity__6ObjectFff, (void*)removeEntity__6ObjectFv, (void*)disableCollision__6ObjectFv, (void*)enableCollision__6ObjectFv, (void*)getEntity__6ObjectCFv, (void*)getPosition__6ObjectFv, (void*)getCollisionDiameter__16ObjectCollidableCFv, (void*)hasRandomAnimations__6ObjectFv, (void*)isMat1Shp1__6ObjectFv, (void*)usesShadowMatrix__6ObjectFv, (void*)getDrawPriority__16ObjectCollidableCFv, (void*)getCollision__16ObjectCollidableCFv, (void*)beforeKartCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyR12KartReactionR14ObjectReaction, (void*)beforeItemCollision__16ObjectCollidableFPQ24Item7ItemObjR12ItemReactionR14ObjectReaction, (void*)onCollision__16ObjectCollidableFPQ24Kart15KartObjectProxy12KartReaction14ObjectReactionRQ23EGG8Vector3f, (void*)onItemCollision__16ObjectCollidableFPQ24Item7ItemObj12ItemReaction14ObjectReactionRQ23EGG8Vector3f, (void*)onNormalCollision__16ObjectCollidableFPQ24Kart15KartObjectProxy, (void*)onWallCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyRCQ23EGG8Vector3f, (void*)checkCollision__16ObjectCollidableFPQ25Field19ObjectCollisionBaseRQ23EGG8Vector3f, (void*)getCollisionTranslation__16ObjectCollidableCFv, (void*)isSolid__16ObjectCollidableCFv, (void*)registerManagedObject__16ObjectCollidableFv, (void*)initEntity__16ObjectCollidableFf, (void*)registerEntity__16ObjectCollidableFff, (void*)getSolidityCenter__16ObjectCollidableCFv};
void* lbl_1_data_1E2E4[7] = {0, 0, (void*)fn_1_26BB90, (void*)fn_1_26C948, (void*)fn_1_26C998, (void*)fn_1_26CA10, (void*)fn_1_26BC08};
void* lbl_1_data_1E300[60] = {0, 0, (void*)ObjSin_ItemBox_destroy, (void*)ObjSin_ItemBox_onStart, (void*)drawDebug__6ObjectFv, (void*)ObjSin_ItemBox_update, (void*)vf18__6ObjectFv, (void*)updateModel__6ObjectFv, (void*)init__16ObjectCollidableFv, (void*)getId__6ObjectCFv, (void*)getName__6ObjectCFv, (void*)ObjSin_ItemBox_getPropertiesBitfield, (void*)getClipInfo__6ObjectCFv, (void*)getBrresName__6ObjectCFv, (void*)getSubFileName__6ObjectCFv, (void*)getLowModelName__6ObjectCFv, (void*)getShadowModelName__6ObjectCFv, (void*)loadModels__6ObjectFv, (void*)loadModels__6ObjectFP5Light, (void*)loadGraphics__6ObjectFP5Light, (void*)loadShadow__10ObjItemboxFv, (void*)loadSound__6ObjectFv, (void*)loadClipInfo__6ObjectFv, (void*)loadAnimations__6ObjectFv, (void*)loadCollision__16ObjectCollidableFv, (void*)loadRoute__6ObjectFv, (void*)setVisible__6ObjectFb, (void*)updateModelMatrix__10ObjItemboxFv, (void*)updateShadow__10ObjItemboxFv, (void*)updateCollision__16ObjectCollidableFv, (void*)updateModelScale__10ObjItemboxFv, (void*)updateShadowScale__6ObjectFv, (void*)getShadowListIdx__6ObjectFv, (void*)vf84__6ObjectFv, (void*)resizeEntity__6ObjectFff, (void*)removeEntity__6ObjectFv, (void*)disableCollision__6ObjectFv, (void*)enableCollision__6ObjectFv, (void*)getEntity__6ObjectCFv, (void*)getPosition__6ObjectFv, (void*)getCollisionDiameter__16ObjectCollidableCFv, (void*)hasRandomAnimations__6ObjectFv, (void*)isMat1Shp1__6ObjectFv, (void*)usesShadowMatrix__6ObjectFv, (void*)getDrawPriority__16ObjectCollidableCFv, (void*)getCollision__16ObjectCollidableCFv, (void*)beforeKartCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyR12KartReactionR14ObjectReaction, (void*)beforeItemCollision__16ObjectCollidableFPQ24Item7ItemObjR12ItemReactionR14ObjectReaction, (void*)onCollision__10ObjItemboxFPQ24Kart15KartObjectProxy12KartReaction14ObjectReactionRQ23EGG8Vector3f, (void*)onItemCollision__16ObjectCollidableFPQ24Item7ItemObj12ItemReaction14ObjectReactionRQ23EGG8Vector3f, (void*)onNormalCollision__10ObjItemboxFPQ24Kart15KartObjectProxy, (void*)onWallCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyRCQ23EGG8Vector3f, (void*)checkCollision__16ObjectCollidableFPQ25Field19ObjectCollisionBaseRQ23EGG8Vector3f, (void*)getCollisionTranslation__16ObjectCollidableCFv, (void*)isSolid__10ObjItemboxCFv, (void*)registerManagedObject__16ObjectCollidableFv, (void*)initEntity__16ObjectCollidableFf, (void*)registerEntity__16ObjectCollidableFff, (void*)getSolidityCenter__16ObjectCollidableCFv, (void*)IsActive__10ObjItemboxFv};
#pragma explicit_zero_data reset
}
