// Moonview Highway cars and trucks. Class layouts adapted from Pulsar (MIT, Copyright (c) 2023 MelgMKW).
#include "geo/obj/ObjectUtil.hpp"
#include "geo/obj/StatePtmfTrigger.hpp"
#include "geo/course/EggEffect.hpp"
#include "field/RailManager.hpp"
#include "field/ObjectCollisionCylinder.hpp"
#include "item/ItemObj.hpp"
using EGG::Vector3f;
using EGG::Matrix34f;
using Field::RailManager;
using System::MapdataGeoObj;
using System::RaceConfig;

extern "C" {
int strcmp(const char*, const char*);
int snprintf(char*, size_t, const char*, ...);
extern int lbl_1_data_2020;
Light* ScnMgr_acquireLight();
float lbl_1_data_12C68 = 50.0f;
float trafficDistance = 50.0f;
float trafficBlend = 0.5f;
float lbl_1_data_12C74 = 200.0f;
float lbl_1_data_12C78 = 100.0f;
float lbl_1_data_12C7C = 3.0f;
float trafficNear = 1600.0f;
float trafficFar = 3000.0f;
float lbl_1_data_12C88 = 9000000.0f;
float lbl_1_data_12C8C = 30.0f;
float lbl_1_data_12C90 = 2.5f;
float trafficSpin = 10.0f;
float lbl_1_data_12C98 = 6.0f;
float lbl_1_data_12C9C = 300.0f;
float lbl_1_data_12CA0 = 5.0f;
float lbl_1_data_12CA4 = 1250.0f;
float trafficRadiusSquared = 1562500.0f;
float lbl_1_data_12CAC = 1.0f;
float trafficWait = 23.0f;
float trafficRise = 40.0f;
float trafficHeight = 350.0f;
float trafficDuration = 5.0f;
float trafficOffset = -0.05f;
}
// The methods of AnmHolder without their default versions, which would add a zero of their own to the constants of this file.
struct AnimationCalls {
  virtual float getFrameCount() const = 0;
  virtual float getFrame() const = 0;
  virtual void setFrame(float frame) = 0;
  virtual void setFrameAndUpdateRate(float frame) = 0;
};
#pragma force_active on
static const u8 trafficColors[][4] = {
  {255,0,0,255}, {0,255,0,255}, {0,0,255,255}, {255,246,0,255}, {255,246,0,128}
};
static const float trafficZero[] = {0.0f};
#pragma force_active reset
#define ZERO trafficZero[0]

namespace Objects {
inline const char* KbomnejiResource() {
  // The resource name shares its string table with the model and math diagnostics.
  return "Kbomneji\0\0\0\0"
         "NW4R:Failed assertion !((u32)p & 0x1f)\0\0"
         "g3d_resfile_ac.h\0\0\0\0"
         "FSqrt: Input is out of the domain.\0\0"
         "arithmetic.h\0\0\0\0\0\0\0";
}
inline const char* KbomnejiDebug() { return "Kbomneji\0\0\0"; }
inline const char* K_bomb_tire00Resource() { return "K_bomb_tire00\0\0"; }
inline const char* K_bomb_tire00Debug() { return "K_bomb_tire00\0\0"; }
class HighwayManager;
class HighwayCar;
typedef StatePtmfTrigger<HighwayCar>::Entry CarStateEntry;

class K_bomb_tire00 : public ObjectCollidable {
public:
  explicit K_bomb_tire00(const MapdataGeoObj& obj) : ObjectCollidable(obj,K_bomb_tire00Debug()) {}
  ~K_bomb_tire00() override {}
  u32 getPropertiesBitfield() override { return 1; }
  const char* getSubFileName() const override { return K_bomb_tire00Resource(); }
  void loadRoute() override {}
  void loadCollision() override {}
  inline void loadAnimations() override;
  virtual u32 getAnimationCount() { return 1; }
  u8 padB0[0x20];
};

class Kbomneji : public ObjectCollidable {
public:
  explicit Kbomneji(const MapdataGeoObj& obj) : ObjectCollidable(obj,KbomnejiDebug()) {}
  ~Kbomneji() override {}
  u32 getPropertiesBitfield() override { return 1; }
  const char* getSubFileName() const override { return KbomnejiResource(); }
  void loadRoute() override {}
  void loadCollision() override {}
  void loadAnimations() override {
    static const char name[12] = "Kbomneji";
    const char* names[] = {name};
    AnmType types[] = {ANM_TYPE_CHR};
    linkAnimations(names,types,1,nullptr);
  }
  virtual u32 getAnimationCount() { return 1; }
  u8 padB0[0x20];
};

inline void K_bomb_tire00::loadAnimations() {
    static const char name[16] = "K_bomb_tire00";
    const char* names[] = {name};
    AnmType types[] = {ANM_TYPE_TEX_SRT};
    linkAnimations(names,types,1,nullptr);
  }

class HighwayCar : public ObjectCollidable, public StatePtmfTrigger<HighwayCar> {
public:
  explicit HighwayCar(const MapdataGeoObj&);
  ~HighwayCar() override;
  const char* getBrresName() const override { return mResName; }
  void loadModels() override;
  f32 getCollisionDiameter() const override;
  void onStart() override;
  void update() override;
  KartReaction onCollision(Kart::KartObjectProxy*,KartReaction,ObjectReaction,Vector3f&) override;
  ItemReaction onItemCollision(Item::ItemObj*,ItemReaction,ObjectReaction,Vector3f&) override;
  void loadCollision() override;
  void updateCollision() override;
  Vector3f getSolidityCenter() const override;
  bool checkCollision(Field::ObjectCollisionBase*, Vector3f&) override;
  void updateShadow() override;
  u32 getPropertiesBitfield() override { return 1; }
  const char* getSubFileName() const override { return mSubFileName; }
  const char* getShadowModelName() const override { return mShadowName; }

  void enterCruise();
  void calcCruise();
  void enterAccelerate();
  void calcAccelerate();
  void enterDecelerate();
  void calcDecelerate();

  K_bomb_tire00* tires;
  Kbomneji* screw;
  HighwayManager* manager;
  ModelDirector* core;
  EGG::Effect* effect;
  Field::ObjectCollisionBase* extraCollision;
  int paint;
  float fastSpeed, slowSpeed;
  char mResName[32], mSubFileName[32], mShadowName[32];
  int type;
  u16 dummyId;
  u8 screens;
  float scale;
  bool onlineOrTimeTrial;
  u16 frameA, frameB;
  Vector3f velocity;
  float speed;
  Vector3f bodyUp, heading, currentNormal, nextNormal;
  int lightIndex, state;
  bool changingSpeed, hitPlayer[12], hit, hitExtra;
  u32 hitFrame;
  float groundY, distanceSquared;
  float heightScale, widthScale;
  u32 respawnFrame;
  bool visible, exploding;
  Vector3f explosion;
  s16 bombPoint;
  float bombT;
  u16 startPoint;
  float startT;
  u16 endPoint;
  float endT, angle, angleStep, spinFrames;
  Vector3f spinAxis;
  bool enlarged;
  float radius;
  bool bounced, landed;
  float offset;
  int counter;
  int unk22C;
  bool rollRight;
};
static_assert(sizeof(HighwayCar) == 0x234);
extern "C" {
HighwayCar::Entry lbl_1_data_12CC4[] = {
  {0,&HighwayCar::enterCruise,&HighwayCar::calcCruise},
  {1,&HighwayCar::enterAccelerate,&HighwayCar::calcAccelerate},
  {2,&HighwayCar::enterDecelerate,&HighwayCar::calcDecelerate}
};
void fn_1_1C7AF0(HighwayCar*);
void fn_1_1C7BA4(HighwayCar*) NEVER_INLINE;
void fn_1_1C7EC8(HighwayCar*) NEVER_INLINE;
void fn_1_1C87A8(HighwayCar*) NEVER_INLINE;
void fn_1_1C8A34(HighwayCar*) NEVER_INLINE;
void fn_1_1C8C4C(HighwayCar*) NEVER_INLINE;
void fn_1_1C907C(HighwayCar*) NEVER_INLINE;
void fn_1_1C9150(HighwayCar*);
void fn_1_1C91EC(HighwayCar*);
void fn_1_1C932C(HighwayCar*);
void fn_1_1C9484(HighwayCar*);
void fn_1_1C9650(HighwayCar*);
void fn_1_1C9688(HighwayCar*);
void fn_1_1C97C8(HighwayCar*);
void fn_1_1C98BC(HighwayCar*);
void fn_1_1C9978(HighwayCar*);
void fn_1_1C99E8(HighwayCar*) NEVER_INLINE;
void fn_1_1C9BAC(HighwayCar*);
void fn_1_1C9BC4(HighwayCar*);
void fn_1_1C9C18(HighwayCar*) NEVER_INLINE;

int KartObjectProxy_getCurDamageType(Kart::KartObjectProxy*);
void fn_1_80BA4(Kart::KartObjectProxy*);
bool fn_1_1CA104(HighwayCar*,const Vector3f&);
void fn_1_1C9560(HighwayCar*,bool);
void fn_1_1C95D8(HighwayCar*,Vector3f&);
Vector3f fn_1_1C8FF4(const Vector3f&, const Vector3f&, float) NEVER_INLINE;
}

HighwayCar::HighwayCar(const MapdataGeoObj& obj) : ObjectCollidable(obj) {
  1.0f;
  1.5f;
  paint = obj.getSetting(3);
  fastSpeed = obj.getSetting(2);
  slowSpeed = obj.getSetting(1);
  screens = lbl_1_data_2020;
  onlineOrTimeTrial = MapObjManager::spInstance->mIsOnline || MapObjManager::spInstance->mIsTimeTrial;
  if (obj.getPathId() == -1) return;
  manager = nullptr;
  initStates(this, lbl_1_data_12CC4);
  RailManager::sInstance->getRail(mGobj->getPathId())->checkSphereFull();
  RailManager::sInstance->getRail(mGobj->getPathId())->checkSpherePartialPush();
  if (!strcmp(getName(), "car_body")) {
    snprintf(mResName,32,"%s","K_car_body");
    type = 0;
  } else if (!strcmp(getName(), "kart_truck")) {
    snprintf(mResName,32,"%s","K_truck");
    type = 1;
  } else if (!strcmp(getName(), "K_bomb_car")) {
    snprintf(mResName,32,"%s","K_bomb_car");
    type = 2;
  } else if (!strcmp(getName(), "K_bomb_car1")) {
    snprintf(mResName,32,"%s","K_bomb_car1");
    type = 2;
  }
  if (paint == 0 && !strcmp(getBrresName(), "K_truck"))
    snprintf(mSubFileName,32,"%s_b",getBrresName());
  else if (paint == 0 && !strcmp(getBrresName(), "K_car_body"))
    snprintf(mSubFileName,32,"%s_b","K_car");
  else if (paint == 1 && !strcmp(getBrresName(), "K_truck"))
    snprintf(mSubFileName,32,"%s_o",getBrresName());
  else if (paint == 1 && !strcmp(getBrresName(), "K_car_body"))
    snprintf(mSubFileName,32,"%s_r","K_car");
  else if (paint == 2 && !strcmp(getBrresName(), "K_truck"))
    snprintf(mSubFileName,32,"%s_g",getBrresName());
  else if (paint == 2 && !strcmp(getBrresName(), "K_car_body"))
    snprintf(mSubFileName,32,"%s_y","K_car");
  else if (!strcmp(getBrresName(),"K_bomb_car")) snprintf(mSubFileName,32,"%s",getBrresName());
  else if (!strcmp(getBrresName(),"K_bomb_car1")) snprintf(mSubFileName,32,"%s",getBrresName());
  snprintf(mShadowName,32,"%s-shadow",mResName);
  if (!strcmp(getName(),"K_bomb_car1")) snprintf(mShadowName,32,"K_bomb_car-shadow",mResName);
  scale = mScale.x;
  lbl_1_data_12C90 = 1.5f * scale;
  if (type == 2) {
    float farClip = getParameter()->data.ClipFar * 10;
    float nearClip = getParameter()->data.ClipNear;
    ClipInfo* clip = ClipInfoManager::spInstance->insert(&mPosition,false,ClipInfoManager::AREA_CLIP_NONE,0,-1,nearClip,ZERO,farClip);
    mClipInfo = clip;
    tires = new K_bomb_tire00(obj);
    tires->mClipInfo = clip;
    tires->init();
    screw = new Kbomneji(obj);
    screw->mClipInfo = clip;
    screw->init();
    screw->mModel->getAnmDirector()->play(0,ZERO,1.0f);
    fn_1_1C9688(this);
    effect = new EGG::Effect("rk_K_bomb_car",0);
  } else {
    tires = nullptr;
    screw = nullptr;
    effect = nullptr;
  }
  switch (type) {
  case 0: dummyId = MapObjManager::spInstance->mObjFlow->getObjectIdByName("car_body_dummy"); break;
  case 1: dummyId = MapObjManager::spInstance->mObjFlow->getObjectIdByName("kart_truck_dummy"); break;
  case 2: dummyId = MapObjManager::spInstance->mObjFlow->getObjectIdByName("K_bomb_car_dummy"); break;
  }
  if (RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId == 10) registerManagedObject();
}

HighwayCar::~HighwayCar() {}

extern "C" Light* ScnMgr_acquireLight();
void HighwayCar::loadModels() { Object::loadModels(ScnMgr_acquireLight()); }

float HighwayCar::getCollisionDiameter() const {
  switch(type) {
  case 0: return 600.0f;
  case 1: return 1100.0f;
  case 2: return 400.0f;
  }
  return ObjectCollidable::getCollisionDiameter();
}

static inline void updateTrafficSpeed(HighwayCar* self) {
  Field::RailInterpolator* route;
  Field::RailPoint* list0;
  Field::RailPoint* list1;
  route = self->mRail;
  int cur0 = route->getCurPointIdx();
  list0 = route->mPoints;
  if (list0[cur0].settings[1] == 0 && list0[route->mNextPointIdx].settings[1] == 1) {
    self->mNextState = 1;
    self->changingSpeed = true;
    return;
  }
  int cur1 = route->mCurrPointIdx;
  list1 = static_cast<const Field::RailInterpolator*>(route)->mPoints;
  if (list1[cur1].settings[1] == 1 && list1[route->mNextPointIdx].settings[1] == 0) {
    self->mNextState = 2;
    self->changingSpeed = true;
    return;
  }
  self->changingSpeed = false;
}

void HighwayCar::onStart() {
  if (mGobj->getPathId() == -1) return;
  Field::RailInterpolator* rail = mRail;
  int initialPoint = mGobj->getData()->settings[0];
  rail->init(initialPoint,ZERO);
  if (RailManager::sInstance->getRail(mGobj->getPathId())->getPoints()[mGobj->getSetting(0)].settings[1] == 1)
    mRail->setSpeed(fastSpeed);
  else if (RailManager::sInstance->getRail(mGobj->getPathId())->getPoints()[mGobj->getSetting(0)].settings[1] == 0)
    mRail->setSpeed(slowSpeed);
  updateTrafficSpeed(this);
  fn_1_1C9650(this);
  setPosition(mRail->getCurPos());
  speed = mRail->mBaseSpeed;
  velocity = Vec3_fromScale(mRail->getCurTangentDir(),speed);
  hit = false;
  hitFrame = 0;
  groundY = ZERO;
  visible = true;
  lbl_1_data_12C88 = trafficFar * trafficFar;
  enlarged = false;
  radius = lbl_1_data_12CA4;
  offset = 40.0f;
  if (type == 1) offset = 20.0f;
  frameA = 32;
  frameB = 46;
  counter = 0;
  if (type == 1) trafficHeight = 300.0f;
  else if (type == 0) trafficHeight = 190.0f;
  if (type == 2) {
    fn_1_1C9484(this);
    effect->create();
    effect->setMtx(&getTransform());
    effect->setScale(mScale.x);
  }
  fn_1_1C907C(this);
  linkSound(0);
}

void HighwayCar::update() {
  calcState();
if (mRail->calc() == 1) {
    fn_1_1C907C(this);
    updateTrafficSpeed(this);
    u16 signal = mRail->getCurPoint().settings[0];
    if (signal == 1) state = 0;
    else if (signal == 2) state = 1;
    else if (signal == 0) state = 2;
  } else state = 3;
  if (!hit) {
    fn_1_1C8C4C(this);
    fn_1_1C9BC4(this);
    fn_1_1C9C18(this);
  } else if (type == 2) fn_1_1C87A8(this);
  else fn_1_1C7EC8(this);
  if (type == 2) {
    fn_1_1C932C(this);
    if (!hit) effect->create();
    if (!visible) effect->kill();
    effect->setMtx(&getTransform());
    effect->setScale(mScale.x);
    effect->calc();
  }
  hitExtra = false;
}
static inline void startSpin(HighwayCar* self) {
  self->hit = true;
  self->bounced = false;
  self->landed = false;
  self->hitFrame = 0;
  self->disableCollision();
  self->angle = ZERO;
  float height;
  float frames = 2.0f * lbl_1_data_12C78;
  float gravity = lbl_1_data_12C7C;
  frames /= gravity;
  float step = 390.0f / frames;
  self->spinAxis = self->bodyUp;
  height = self->mPosition.y;
  self->spinFrames = frames;
  self->groundY = height;
  self->angleStep = step;
}
static inline void crashVehicle(HighwayCar* self) {
  if (self->type == 2) fn_1_1C7BA4(self);
  else startSpin(self);
}
static inline void hitByKart(HighwayCar* self, Kart::KartObjectProxy* kart, KartReaction reaction) {
  if (reaction != 0) self->hitPlayer[kart->getPlayerIdx()] = true;
  if (!self->hit) {
    fn_1_800C4(kart, true);
    crashVehicle(self);
  }
}
struct TrafficManagerView { u8 pad00[0x120]; int* timers; };
KartReaction HighwayCar::onCollision(Kart::KartObjectProxy* kart, KartReaction reaction, ObjectReaction response, Vector3f& push) {
  if (type != 2) {
    if (!hitExtra) {
      Vector3f normal = push;
      normal.normalise2();
      if (normal.y > 0.9f) return (KartReaction)0x1d;
    }
  } else {
    push.set(ZERO);
    if (counter == 1) {
      if (reaction == 0x20) reaction = (KartReaction)10;
      push.set(ZERO);
    }
  }
  if (manager) {
    s16 row = getHitTableColumn__13MapObjManagerFPCQ24Kart15KartObjectProxy(kart);
    if (((TrafficManagerView*)manager)->timers[kart->getPlayerIdx()] < 200) {
      reaction = (KartReaction)((HitTable*)MapObjManager::spInstance->mHitTableKart)->get(dummyId,row);
      response = (ObjectReaction)((HitTable*)MapObjManager::spInstance->mHitTableKartObj)->get(dummyId,row);
    }
  }
  switch(response) {
  case OBJECT_REACTION_NONE: {
    bool hitKart = reaction != 0 && reaction != 8;
    if (hitKart) {
      hitPlayer[kart->getPlayerIdx()] = true;
      if (!fn_1_1CA104(this,kart->getPos()) && !hitExtra) reaction = (KartReaction)0x19;
      push.set(ZERO);
    }
    break;
  }
  case OBJECT_REACTION_3: hitByKart(this,kart,reaction); break;
  case OBJECT_REACTION_5: hitByKart(this,kart,reaction); break;
  }
  if (response == 0 && type != 2 && reaction != 0x19 && reaction != 8 && KartObjectProxy_getCurDamageType(kart) != 5) fn_1_80BA4(kart);
  return reaction;
}

static inline void hitByItem(HighwayCar* self, Item::ItemObj* item) {
  if (self->hit) return;
  if (item && item->mObjId == 9) self->enlarged = true;
  crashVehicle(self);
}

ItemReaction HighwayCar::onItemCollision(Item::ItemObj* item, ItemReaction reaction, ObjectReaction response, Vector3f& speed) {
  switch (response) {
  case OBJECT_REACTION_3: hitByItem(this,item); break;
  case OBJECT_REACTION_4: hitByItem(this,item); break;
  case OBJECT_REACTION_5: hitByItem(this,item); break;
  case OBJECT_REACTION_6: hitByItem(this,item); break;
  }
  return reaction;
}

void HighwayCar::loadCollision() {
  if (type == 1) {
    ObjectCollidable::loadCollision();
    extraCollision = new Field::ObjectCollisionCylinder(190.0f, 500.0f, getSolidityCenter());
  } else if (type == 0) {
    ObjectCollidable::loadCollision();
    extraCollision = new Field::ObjectCollisionCylinder(150.0f, 200.0f, getSolidityCenter());
  } else if (type == 2) ObjectCollidable::loadCollision();
}

void HighwayCar::updateCollision() {
  if (!getCollision()) return;
  getCollision()->transform(getTransform(),mScale,velocity);
  Matrix34f matrix;
  makeUpForwardMatrix__7ObjectsFRCQ23EGG8Vector3fRCQ23EGG8Vector3fRQ23EGG9Matrix34f(getColumn__5FieldFRCQ23EGG9Matrix34fi(getTransform(),2),RKSystem_ey,matrix);
  setColumn(matrix,3,getColumn__5FieldFRCQ23EGG9Matrix34fi(getTransform(),3));
  if (type != 2) extraCollision->transform(matrix,mScale,velocity);
}

Vector3f HighwayCar::getSolidityCenter() const {
  if (type == 1) return Vector3f(ZERO,300.0f,ZERO);
  if (type == 0) return Vector3f(ZERO,100.0f,ZERO);
  return lbl_802A4100;
}

void HighwayCar::enterCruise() {}
void HighwayCar::calcCruise() {}
void HighwayCar::enterAccelerate() {}
void HighwayCar::calcAccelerate() {
  speed += lbl_1_data_12C74;
  if (speed > fastSpeed) { speed = fastSpeed; mNextState = 0; }
  mRail->setSpeed(speed);
  velocity = Vec3_fromScale(mRail->getCurTangentDir(),speed);
}
void HighwayCar::enterDecelerate() {}
void HighwayCar::calcDecelerate() {
  speed -= lbl_1_data_12C74;
  if (speed < slowSpeed) { speed = slowSpeed; mNextState = 0; }
  mRail->setSpeed(speed);
  velocity = Vec3_fromScale(mRail->getCurTangentDir(),speed);
}

extern "C" void fn_1_1C7AF0(HighwayCar* self) {
  self->hit = true;
  self->bounced = false;
  self->landed = false;
  self->hitFrame = 0;
  self->disableCollision();
  self->angle = ZERO;
  float frames = 2.0f * lbl_1_data_12C78;
  float gravity = lbl_1_data_12C7C;
  frames /= gravity;
  float step = 390.0f / frames;
  self->spinAxis = self->bodyUp;
  float height = self->mPosition.y;
  self->spinFrames = frames;
  self->groundY = height;
  self->angleStep = step;
}

extern "C" void fn_1_1C7BA4(HighwayCar* self) {
  if (self->hit) return;
  self->hit = true;
  self->exploding = true;
  self->hitFrame = 0;
  Kbomneji* screw = self->screw;
  float frame = ((AnimationCalls*)screw->mModel->getAnmDirector()->getActive(ANM_TYPE_CHR))->getFrame();
  ((AnimationCalls*)screw->mModel->getAnmDirector()->getActive(ANM_TYPE_CHR))->setFrameAndUpdateRate(frame);
  fn_1_1C9560(self,false);
  self->respawnFrame = 0;
  self->heightScale = ZERO;
  self->widthScale = ZERO;
  self->explosion = self->mPosition;
  self->bombPoint = self->mRail->mCurrPointIdx;
  self->bombT = self->mRail->getSegmentT();
  self->rollRight = false;
  if (!self->enlarged) self->radius = lbl_1_data_12CA4;
  else self->radius = lbl_1_data_12CA4 * lbl_1_data_12CAC;
  self->mRail->getPathLocation(self->radius, self->startPoint, self->startT);
  Field::RailInterpolator* rail = self->mRail;
  rail->getPathLocation(rail->getRailLength() - self->radius, self->endPoint, self->endT);
  fn_1_1C97C8(self);
  fn_1_1C99E8(self);
  int id = self->getId();
  RaceConfig* config = RaceConfig::spInstance;
  MissionRaceView* race = (MissionRaceView*)System::RaceManager::spInstance;
  if (config->mRaceScenario.mSettings.mGameMode == RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT &&
      (int)config->mRaceScenario.mCompetitionSettings.objective == 5) {
    MissionModeView* mode = race->mMode;
    if (id < 1 || mode->countsHit(id)) mode->mHits++;
  }
  self->startSoundLimited(0x210, ZERO);
}

namespace Output {
#ifdef __MWERKS__
extern "C" void Vec3_scale(Vector3f*, const Vector3f*, float);
extern "C" void VEC3_sub(Vector3f*, const Vector3f*, const Vector3f*);
extern "C" void Vec3_add(Vector3f*, const Vector3f*, const Vector3f*);
#else
static inline void Vec3_scale(Vector3f* out, const Vector3f* a, float s) {
  *out = ::Vec3_scale(*a, s);
}
static inline void VEC3_sub(Vector3f* out, const Vector3f* a, const Vector3f* b) {
  *out = ::VEC3_sub(*a, *b);
}
static inline void Vec3_add(Vector3f* out, const Vector3f* a, const Vector3f* b) {
  *out = ::Vec3_add(*a, *b);
}
#endif
}
extern "C" { float lbl_1_bss_4B90; }
extern "C" void fn_1_1CA1D8(HighwayCar*, const Matrix34f&, const Vector3f&, Vector3f&);
static inline float product(float a, float b) { return a * b; }
static inline float radians(float value) { return product(value,0.017453292f); }
static inline float halfLength(HighwayCar* self) {
  1500.0f;
  float unit = self->mScale.z;
  float length = (1500.0f * unit) / 2.0f;
  if (self->type == 1) length = (trafficNear * unit) / 2.0f;
  return length;
}

static inline void smoothHeading(HighwayCar* self, const Vector3f& heading) {
  self->heading.x += 0.1f * (heading.x - self->heading.x);
  self->heading.z += 0.1f * (heading.z - self->heading.z);
  self->heading.y = heading.y;
  self->heading.normalise2();
}
extern "C" void fn_1_1C7EC8(HighwayCar* self) {
  float length = halfLength(self);
  EGG::Matrix34f_aligned8 basis, landing, bounce;
  Vector3f direction, behind, tangent, heading, normal;
  self->mRail->evalPositionAndTangentBehind(length,behind,tangent);
  direction = VEC3_sub(self->mRail->getCurPos(),behind);
  direction.normalise2();
  smoothHeading(self,direction);
  heading = self->heading;
  makeForwardMatrix__7ObjectsFRCQ23EGG8Vector3fRQ23EGG9Matrix34f(heading,basis);
  normal = getColumn__5FieldFRCQ23EGG9Matrix34fi(basis,1);
  if (heading.y > 0.05f) trafficWait = 20.0f;
  else trafficWait = heading.y < -0.05f ? 33.0f : 24.0f;
  float step = self->angleStep;
  float sign = -1.0f;
  if (self->rollRight) sign = 1.0f;
  if (self->bounced) step = sign * trafficWait / (0.3f * self->spinFrames);
  if (!self->bounced) {
    rotateAroundAxis__7ObjectsFRCQ23EGG8Vector3fRQ23EGG8Vector3ff(heading,normal,self->hitFrame * radians(self->angleStep));
  } else {
    rotateAroundAxis__7ObjectsFRCQ23EGG8Vector3fRQ23EGG8Vector3ff(heading,normal,self->spinFrames * radians(self->angleStep) -
      (self->hitFrame - self->spinFrames) * radians(step));
  }
  normal.normalise2();
  heading.normalise2();
  self->setPosition(VEC3_sub(self->mRail->getCurPos(),Vec3_scale(Vec3_scale(heading,length),0.5f)));
  float height;
  if (self->bounced) height = calcParabola__7ObjectsFUlff(0.3f * lbl_1_data_12C78,self->hitFrame - self->spinFrames,lbl_1_data_12C7C);
  else {
    float speed = lbl_1_data_12C78;
    height = calcParabola__7ObjectsFUlff(speed,self->hitFrame,lbl_1_data_12C7C);
  }
  Vector3f right(trafficHeight,lbl_1_bss_4B90,ZERO);
  Vector3f left(-trafficHeight,lbl_1_bss_4B90,ZERO);
  Vector3f rightWorld, leftWorld;
  fn_1_1CA1D8(self,self->getTransform(),right,rightWorld);
  fn_1_1CA1D8(self,self->getTransform(),left,leftWorld);
  float y = self->groundY + height;
  float z = self->mPosition.z;
  float x = self->mPosition.x;
  Vector3f position(x,y,z);
  Vector3f a,b;
  a = Vec3_add(position,rightWorld);
  b = Vec3_add(position,leftWorld);
  float lowest = a.y, side = ZERO;
  if (lowest > b.y) { lowest = b.y; side = 1.0f; }
  if (lowest < self->mPosition.y && self->hitFrame > 5 && !self->bounced && !self->landed) {
    self->bounced = true;
    if (side != ZERO) self->rollRight = true;
    self->spinFrames = self->hitFrame;
    self->mModel->getMtx(landing);
    self->setTransform(landing);
    float low = rightWorld.y;
    if (low > leftWorld.y) low = leftWorld.y;
    self->setPositionY(self->mPosition.y - low);
    self->groundY = self->mPosition.y;
    if (self->type == 0) self->startSoundLimited(0x205,ZERO);
    else self->startSoundLimited(0x20d,ZERO);
  } else if (lowest < self->mPosition.y && self->hitFrame > 5.0f + self->spinFrames && self->bounced && !self->landed) {
    self->hit = false;
    self->enableCollision();
    self->landed = true;
    self->spinFrames = self->hitFrame;
    self->mModel->getMtx(bounce);
    self->setTransform(bounce);
    float low = rightWorld.y;
    if (low > leftWorld.y) low = leftWorld.y;
    self->setPositionY(self->mPosition.y - low);
    self->groundY = self->mPosition.y;
    self->bodyUp = getColumn__5FieldFRCQ23EGG9Matrix34fi(self->getTransform(),1);
    if (self->type == 0) self->startSoundLimited(0x205,ZERO);
    else self->startSoundLimited(0x20d,ZERO);
  } else {
    self->setPositionY(self->groundY + height);
    self->heading = heading;
    self->bodyUp = normal;
    self->setUpAndForward(self->bodyUp,self->heading);
  }
  self->hitFrame++;
}

extern "C" {
extern void* spInstance__Q24Item11ItemManager;
void hitObjs__Q24Item11ItemManagerFRCQ23EGG8Vector3fQ24Item9ItemObjIdf(void*,const Vector3f&,int,float);
}
extern "C" void fn_1_1C87A8(HighwayCar* self) {
  if (self->hitFrame >= lbl_1_data_12C9C && !self->respawnFrame) fn_1_1C8A34(self);
  if (self->respawnFrame && self->hitFrame > self->respawnFrame + lbl_1_data_12CA0) {
    self->enableCollision();
    self->hit = false;
    Kbomneji* screw = self->screw;
    float frame = ((AnimationCalls*)screw->mModel->getAnmDirector()->getActive(ANM_TYPE_CHR))->getFrame();
    screw->mModel->getAnmDirector()->play(0,frame,1.0f);
  }
  if (self->hitFrame >= self->frameB) {
    if (self->exploding) {
      self->disableCollision();
      fn_1_1C98BC(self);
      fn_1_1C9BAC(self);
    }
    self->exploding = false;
    self->enlarged = false;
    self->counter = 0;
  } else {
    if (self->hitFrame >= self->frameA) self->counter = 1;
    else self->counter = 0;
    hitObjs__Q24Item11ItemManagerFRCQ23EGG8Vector3fQ24Item9ItemObjIdf(spInstance__Q24Item11ItemManager,self->mPosition,9,self->radius);
  }
  if (!self->exploding) self->setPosition(self->mRail->getCurPos());
  if (!self->exploding) fn_1_1C8C4C(self);
  self->hitFrame++;
}

extern "C" void fn_1_1C8A34(HighwayCar* self) {
  fn_1_1C9560(self,true);
  float elapsed = self->hitFrame - lbl_1_data_12C9C;
  float angle = 6.2831855f * elapsed / (4.0f * trafficSpin);
  self->heightScale = lbl_1_data_12C90 * nw4r::math::SinFIdx(40.743664f * angle);
  if (elapsed > trafficSpin && self->heightScale <= self->scale) {
    self->respawnFrame = self->hitFrame;
    Vector3f scale(self->scale,self->scale,self->scale);
    self->setScale(scale);
    self->tires->setScale(scale);
    self->screw->setScale(scale);
  } else {
    self->widthScale += 0.1f;
    if (self->widthScale > self->scale) self->widthScale = self->scale;
    Vector3f scale(self->widthScale,self->heightScale,self->widthScale);
    self->setScale(scale);
    self->tires->setScale(scale);
    self->screw->setScale(scale);
    if (ZERO == elapsed) self->startSoundLimited(0x211,ZERO);
  }
}

extern "C" void fn_1_1C8C4C(HighwayCar* self) {
  EGG::Matrix34f_aligned8 basis;
  Vector3f normal, direction, tangent, behind;
  float t = self->mRail->getSegmentT();
  Vector3f a,b,sum;
  Output::Vec3_scale(&a,&self->currentNormal,1.0f-t);
  Output::Vec3_scale(&b,&self->nextNormal,t);
  Output::Vec3_add(&sum,&a,&b);
  normal = sum;
  bool small = normal.z*normal.z + (normal.x*normal.x + normal.y*normal.y) <= FLT_EPSILON;
  if (small) normal = RKSystem_ey;
  normal.normalise2();
  if (self->type != 2) {
    float length = halfLength(self);
    self->mRail->evalPositionAndTangentBehind(length,behind,tangent);
    direction = VEC3_sub(self->mRail->getCurPos(),behind);
    direction.normalise2();
    smoothHeading(self,direction);
    if (self->heading.y > trafficOffset) {
      self->setPosition(VEC3_sub(self->mRail->getCurPos(),Vec3_scale(Vec3_scale(self->heading,length),0.5f)));
    } else {
      self->setPosition(VEC3_sub(VEC3_sub(self->mRail->getCurPos(),Vec3_scale(Vec3_scale(self->heading,length),0.5f)),Vec3_scale(RKSystem_ey,trafficDuration)));
    }
    makeForwardMatrix__7ObjectsFRCQ23EGG8Vector3fRQ23EGG9Matrix34f(self->heading,basis);
    self->bodyUp = getColumn__5FieldFRCQ23EGG9Matrix34fi(basis,1);
  } else {
    direction = self->mRail->getCurTangentDir();
    self->heading = fn_1_1C8FF4(self->heading,direction,0.1f);
    self->heading.normalise2();
    self->setPosition(self->mRail->getCurPos());
    self->bodyUp = fn_1_1C8FF4(self->bodyUp,normal,0.1f);
    self->bodyUp.normalise2();
  }
  self->setUpAndForward(self->bodyUp,self->heading);
}

extern "C" __declspec(noinline) Vector3f fn_1_1C8FF4(const Vector3f& a, const Vector3f& b, float t) {
  Vector3f diff, scaled, sum;
  Output::VEC3_sub(&diff, &b, &a);
  Output::Vec3_scale(&scaled, &diff, t);
  Output::Vec3_add(&sum, &a, &scaled);
  const Vector3f& result = sum;
  return result;
}

extern "C" void fn_1_1C907C(HighwayCar* self) {
  self->mRail->getFloorNrm(self->mRail->mCurrPointIdx,self->currentNormal);
  self->mRail->getFloorNrm(self->mRail->mNextPointIdx,self->nextNormal);
  s32 first = -2, next = -2;
  self->mRail->getFloorVariant(self->mRail->mCurrPointIdx,first);
  self->mRail->getFloorVariant(self->mRail->mNextPointIdx,next);
  if (first == 2 && next == 2) self->lightIndex = 2;
  else if (first == 1 && next == 1) self->lightIndex = 1;
  else self->lightIndex = 0;
  ((u8*)self->mModel->mLight)[0x21] = self->lightIndex;
}

extern "C" void fn_1_1C9150(HighwayCar* self) {
  Field::RailPoint* list0;
  Field::RailPoint* list1;
  Field::RailInterpolator* route;
  route = self->mRail;
  int cur0 = route->getCurPointIdx();
  list0 = route->mPoints;
  if (list0[cur0].settings[1] == 0 && list0[route->mNextPointIdx].settings[1] == 1) {
    self->mNextState = 1;
    self->changingSpeed = true;
    return;
  }
  int cur1 = route->mCurrPointIdx;
  list1 = static_cast<const Field::RailInterpolator*>(route)->mPoints;
  if (list1[cur1].settings[1] == 1 && list1[route->mNextPointIdx].settings[1] == 0) {
    self->mNextState = 2;
    self->changingSpeed = true;
    return;
  }
  self->changingSpeed = false;
}

extern "C" void fn_1_1C91EC(HighwayCar* self) {
  if (self->mRail->calc() == 1) {
    fn_1_1C907C(self);
    updateTrafficSpeed(self);
    u16 signal = self->mRail->getCurPoint().settings[0];
    if (signal == 1) self->state = 0;
    else if (signal == 2) self->state = 1;
    else if (signal == 0) self->state = 2;
  } else self->state = 3;
}

extern "C" void fn_1_1C932C(HighwayCar* self) {
  self->tires->setTransformAndPosition(self->getTransform());
  self->screw->setTransformAndPosition(self->getTransform());
}

extern "C" void fn_1_1C9484(HighwayCar* self) {
  self->tires->mModel->getAnmDirector()->play(0, ZERO, 1.0f);
  Kbomneji* screw = self->screw;
  float frame = ((AnimationCalls*)screw->mModel->getAnmDirector()->getActive(ANM_TYPE_CHR))->getFrame();
  screw->mModel->getAnmDirector()->play(0,frame,1.0f);
  fn_1_1C9978(self);
}

extern "C" void fn_1_1C9560(HighwayCar* self, bool visible) {
  self->visible = visible;
  self->setVisible(visible);
  self->tires->setVisible(visible);
  self->screw->setVisible(visible);
}

extern "C" void fn_1_1C95D8(HighwayCar* self, Vector3f& scale) {
  { Object* obj = self;
  float z = scale.z;
  float y = scale.y;
  float x = scale.x;
  obj->mDirtyFlags |= Object::DIRTY_SCALE;
  obj->mScale.x = x;
  obj->mScale.y = y;
  obj->mScale.z = z;
  }
  { Object* obj = self->tires;
  float z = scale.z;
  float y = scale.y;
  float x = scale.x;
  obj->mDirtyFlags |= Object::DIRTY_SCALE;
  obj->mScale.x = x;
  obj->mScale.y = y;
  obj->mScale.z = z;
  }
  { Object* obj = self->screw;
  float z = scale.z;
  float y = scale.y;
  float x = scale.x;
  obj->mDirtyFlags |= Object::DIRTY_SCALE;
  obj->mScale.x = x;
  obj->mScale.y = y;
  obj->mScale.z = z;
  }
}

extern "C" void fn_1_1C9650(HighwayCar* self) {
  for (int i = 0; i < 12; i++) self->hitPlayer[i] = false;
}

extern "C" void fn_1_1C9688(HighwayCar* self) {
  self->core = new ModelDirector(11,self->getClipInfo(),0);
  nw4r::g3d::ResFile file;
  ModelDirector::bindResFile(file, 0, "bombCore.brres");
  self->core->load("bombCore",file,nullptr);
  self->core->linkAnimation(0,file,"bombCore",ANM_TYPE_CHR,0,nullptr,9);
  self->core->linkAnimation(1,file,"bombCore",ANM_TYPE_TEX_SRT,0,nullptr,9);
  self->core->linkAnimation(2,file,"bombCoreRed",ANM_TYPE_CLR,0,nullptr,9);
}

extern "C" void fn_1_1C97C8(HighwayCar* self) {
  if (!self->enlarged) self->radius = lbl_1_data_12CA4;
  else self->radius = lbl_1_data_12CA4 * lbl_1_data_12CAC;
  float value = self->radius / self->getCollisionSizeX();
  self->mDirtyFlags |= Object::DIRTY_SCALE;
  self->mScale.set(value,value,value);
  self->resizeEntity(self->radius,ZERO);
}

extern "C" void fn_1_1C98BC(HighwayCar* self) {
  self->mDirtyFlags |= Object::DIRTY_SCALE;
  self->mScale.set(self->scale,self->scale,self->scale);
  self->resizeEntity(self->getCollisionSizeX(),ZERO);
}

extern "C" void fn_1_1C9978(HighwayCar* self) {
  self->core->prepareAllAnimations();
  lbl_1_data_12C98 = ((AnimationCalls*)self->core->getAnmDirector()->getActive(ANM_TYPE_CHR))->getFrameCount();
  self->core->setVisible(false);
}

extern "C" {
extern void* sInstance__Q27Effects3Mgr;
bool EffectMgr_isEveryoneLookingForwards(void*);
void setMtx__Q23EGG6EffectFRCQ23EGG9Matrix34f(EGG::Effect*, const Matrix34f*);
void setScale__Q23EGG6EffectFf(EGG::Effect*,float);
}
extern "C" void fn_1_1C99E8(HighwayCar* self) {
  bool skip = self->getClipInfo()->isClipped() && EffectMgr_isEveryoneLookingForwards(sInstance__Q27Effects3Mgr);
  if (!skip) {
    float factor = lbl_1_data_12CA4 / 900.0f;
    if (self->enlarged) factor *= lbl_1_data_12CAC;
    EGG::Effect explosion("rk_bombHei",0);
    explosion.create();
    setMtx__Q23EGG6EffectFRCQ23EGG9Matrix34f(&explosion,&self->getTransform());
    setScale__Q23EGG6EffectFf(&explosion,factor);
    explosion.calc();
    self->core->setVisible(true);
    self->core->setMtx(self->getTransform());
    self->core->setScale(factor);
    self->core->getAnmDirector()->play(0,ZERO,1.0f);
    self->core->getAnmDirector()->play(1,ZERO,1.0f);
    self->core->getAnmDirector()->play(2,ZERO,1.0f);
  }
}

extern "C" void fn_1_1C9BAC(HighwayCar* self) {
  self->core->setVisible(false);
}

extern "C" void fn_1_1C9BC4(HighwayCar* self) {
  switch (self->type) {
  case 0: self->holdSoundLimited(0x1fc,self->speed); break;
  case 1: self->holdSoundLimited(0x206,self->speed); break;
  case 2: if (self->visible) self->holdSoundLimited(0x20e,self->speed); break;
  }
}

struct TrafficCamera {
    virtual const Matrix34f* getViewMtx(); // 0x08
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual Vector3f getPos();            // 0x20
};

struct TrafficCameraHolder {
    u8 pad00[0x6c];
    TrafficCamera* cam;
};

struct TrafficCameraMgr {
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    s32 count;          // 0x04
    TrafficCameraHolder** arr; // 0x08

    TrafficCameraHolder* getHolder(s32 idx) {
        bool ok = (idx >= 0 && idx < count);
        if (!ok) {
            v18();
        }
        return arr[idx];
    }
};

extern "C" {
extern TrafficCameraMgr lbl_1_bss_4188;
void BaseCamera_getLookVector(Vector3f*, TrafficCamera*);
void fn_1_1959D8(Vector3f*,const Matrix34f*,int);
}
extern "C" void fn_1_1C9C18(HighwayCar* self) {
  if (self->type == 2) return;
  union { double align; float values[4]; } distances;
  float* d0 = distances.values;
  if (((u8*)&self->getClipInfo()->mFlags)[0] & 1) *d0 = -1.0f;
  else *d0 = self->getClipInfo()->mCameraDistanceSquared[0];
  self->distanceSquared = distances.values[0];
  for (int i = 1; i < self->screens; i++) {
    if (((u8*)&self->getClipInfo()->mFlags)[i] & 1) distances.values[i] = -1.0f;
    else {
      distances.values[i] = self->getClipInfo()->mCameraDistanceSquared[i];
      if (distances.values[i] <= self->distanceSquared || self->distanceSquared < ZERO) self->distanceSquared = distances.values[i];
    }
  }
  for (int i = 0; i < self->screens; i++) {
    if (distances.values[i] < ZERO || !(distances.values[i] < lbl_1_data_12C88)) continue;
    EGG::Matrix34f_aligned8 transform, view, inv, rotation;
    Vector3f target;
    Vector3f camera = lbl_1_bss_4188.getHolder(i)->cam->getPos();
    Vector3f look,axis;

    BaseCamera_getLookVector(&look,lbl_1_bss_4188.getHolder(i)->cam);
    (Matrix34f&)view = *lbl_1_bss_4188.getHolder(i)->cam->getViewMtx();
    look.y = ZERO;
    look.normalise2();
    view.inverseTo(inv);
    setColumn(inv,3,lbl_802A4100);
    fn_1_1959D8(&axis,&inv,1);
    axis.normalise2();
    rotation.setAxisRotation(axis,3.1415927f);
    setColumn(rotation,3,lbl_802A4100);
    inv.multiplyTo(rotation,transform);
    target = VEC3_sub(camera,Vec3_scale(look,800.0f));
    Vector3f position = self->mPosition;
    Vector3f back,delta;
    camera.y = ZERO;
    position.y = ZERO;
    target.y = ZERO;
    Output::VEC3_sub(&back,&target,&camera);
    Output::VEC3_sub(&delta,&position,&camera);
    back.normalise2();
    delta.normalise2();
    const Vector3f& tangent = self->mRail->getCurTangentDir();
    bool toward = tangent.z*back.z + (tangent.x*back.x + tangent.y*back.y) < -0.5f;
    if (toward) {
      float cosAngle = cosDeg(lbl_1_data_12C8C);
      bool near = back.z*delta.z + (back.x*delta.x + back.y*delta.y) >= cosAngle;
      if (near) {
        if (self->type == 0) self->startSoundLimited(0x1fd,ZERO);
        else if (self->type == 1) self->startSoundLimited(0x207,ZERO);
        break;
      }
    }
  }
}

extern "C" bool fn_1_1CA104(HighwayCar* self, const Vector3f& point) {
  Vector3f forward = getColumn__5FieldFRCQ23EGG9Matrix34fi(self->getTransform(),2);
  forward.y = ZERO;
  forward.normalise2();
  Vector3f delta = VEC3_sub(point,self->mPosition);
  delta.y = ZERO;
  delta.normalise2();
  float threshold = cosDeg(self->offset);
  return forward.z*delta.z + (forward.x*delta.x + forward.y*delta.y) >= threshold;
}

extern "C" void fn_1_1CA1D8(HighwayCar* self, const Matrix34f& matrix, const Vector3f& in, Vector3f& out) {
  EGG::Matrix34f_aligned8 local;
  (Matrix34f&)local = matrix;
  setColumn(local,3,lbl_802A4100);
  out = local.multVector(in);
}

bool HighwayCar::checkCollision(Field::ObjectCollisionBase* other, Vector3f& distance) {
  Vector3f result = lbl_802A4100;
  bool collided = other->check(*mCollision,result);
  distance = result;
  if (!collided) {
    if (type == 2) return collided;
    collided = other->check(*extraCollision,result);
    distance = result;
    hitExtra = collided;
  }
  return collided;
}

void HighwayCar::updateShadow() { mShadowModel->setMtx(getTransform()); }

} // namespace Objects
