// Moonview Highway traffic. Class layouts adapted from Pulsar (MIT, Copyright (c) 2023 MelgMKW).
#include "geo/ObjectCollidable.hpp"
#include "field/RailManager.hpp"
#include "model/AnmDirector.hpp"

extern "C" int strcmp(const char*, const char*);
extern const EGG::Vector3f lbl_802A4100, lbl_802A4148;
#pragma force_active on
static const float zero[] = {0.0f};
#pragma force_active reset
#define ZERO zero[0]
using Field::RailManager;
using EGG::Vector3f;

namespace Objects {
class K_car_tire;
class K_truck_tire;
class K_car_light;
class K_truck_light;
class HighwayManager;

struct TrafficVehicle : ObjectCollidable {
  u8 padB0[0x28];
  HighwayManager* manager;
  u8 padDC[0x78];
  int type;
  u8 pad158[0x54];
  int state;
  bool active, hitPlayer[12], hit;
  u8 pad1BE[10];
  float distanceSquared;
  u8 pad1CC[12];
  bool canCollide, exploding;
  Vector3f explosion;
  u8 pad1E8[8];
  u16 startPoint;
  float startT;
  u16 endPoint;
  float endT;
  u8 pad200[0x1c];
  float radius;
};

class HighwayManager : public ObjectCollidable {
public:
  HighwayManager();
  ~HighwayManager() override;
  void onStart() override;
  void update() override;
  u32 getPropertiesBitfield() override { return 1; }
  void loadModels() override {}
  void loadRoute() override {}
  void loadCollision() override {}
  void loadClipInfo() override {}

  int tireCount, lightCount;
  K_car_tire** carTires;
  K_truck_tire** truckTires;
  K_car_light** carLights;
  K_truck_light** truckLights;
  TrafficVehicle** cars;
  TrafficVehicle** trucks;
  TrafficVehicle** bombs;
  ObjectCollidable** signs;
  TrafficVehicle** vehicles;
  int carCount, truckCount, signCount, bombCount, vehicleCount;
  int registeredCars, registeredTrucks, registeredSigns, registeredBombs;
  int playerCount;
  u16* nearRoute0;
  u16* nearRoute1;
  u16 maxPoints, searchRange;
  u8 pad110[0x10];
  int* hitTimers;
  float drawDistance, drawDistanceSquared;
};
static_assert(sizeof(HighwayManager) == 0x12c);

class K_car_tire : public ObjectCollidable {
public:
  K_car_tire(const Vector3f& scale) : ObjectCollidable("K_car_tire\0", lbl_802A4100, lbl_802A4148, scale, 0), active(false), index(-1) {}
  ~K_car_tire() override {}
  u16 getId() const override { return 1; }
  u32 getPropertiesBitfield() override { return 1; }
  const char* getBrresName() const override { return "K_car_body\0"; }
  const char* getSubFileName() const override { return "K_car_tire\0\0\0\0\0"; }
  void loadRoute() override {}
  void loadCollision() override {}
  void loadAnimations() override {
    static const char name0[12] = "K_car_tire";
    const char* names[] = {name0};
    AnmType types[] = {ANM_TYPE_TEX_SRT};
    linkAnimations(names, types, 1, nullptr);
  }
  virtual u32 getAnimationCount() { return 1; }

  bool active;
  int index;
  void release() { index = -1; hide(); }
  void hide() { active = false; setVisible(false); }
  void show(int animation) {
    mModel->getAnmDirector()->play(animation, ZERO, 1.0f);
    active = true;
    setVisible(true);
  }
};

class K_truck_tire : public ObjectCollidable {
public:
  K_truck_tire(const Vector3f& scale) : ObjectCollidable("K_truck_tire\0\0\0\0\0\0\0", lbl_802A4100, lbl_802A4148, scale, 0), active(false), index(-1) {}
  ~K_truck_tire() override {}
  u16 getId() const override { return 1; }
  u32 getPropertiesBitfield() override { return 1; }
  const char* getBrresName() const override { return "K_truck"; }
  const char* getSubFileName() const override { return "K_truck_tire\0\0\0"; }
  void loadRoute() override {}
  void loadCollision() override {}
  void loadAnimations() override {
    static const char name0[16] = "K_truck_tire";
    const char* names[] = {name0};
    AnmType types[] = {ANM_TYPE_TEX_SRT};
    linkAnimations(names, types, 1, nullptr);
  }
  virtual u32 getAnimationCount() { return 1; }

  bool active;
  int index;
  void release() { index = -1; hide(); }
  void hide() { active = false; setVisible(false); }
  void show(int animation) {
    mModel->getAnmDirector()->play(animation, ZERO, 1.0f);
    active = true;
    setVisible(true);
  }
};

class K_car_light : public ObjectCollidable {
public:
  K_car_light(const Vector3f& scale) : ObjectCollidable("K_car_light", lbl_802A4100, lbl_802A4148, scale, 0), active(false), index(-1) {}
  ~K_car_light() override {}
  u16 getId() const override { return 1; }
  u32 getPropertiesBitfield() override { return 1; }
  const char* getBrresName() const override { return "K_car_body\0"; }
  const char* getSubFileName() const override { return "K_car_light"; }
  void loadRoute() override {}
  void loadCollision() override {}
  void loadAnimations() override {
    static const char name0[12] = "K_car_light";
    static const char name1[20] = "K_car_light_left";
    static const char name2[12] = "K_car_light";
    static const char name3[20] = "K_car_light_left";
    const char* names[] = {name0, name1, name2, name3};
    AnmType types[] = {ANM_TYPE_TEX_PAT, ANM_TYPE_TEX_PAT, ANM_TYPE_TEX_SRT, ANM_TYPE_TEX_SRT};
    linkAnimations(names, types, 4, nullptr);
  }
  virtual u32 getAnimationCount() { return 4; }

  bool active;
  int index;
  void release() { index = -1; hide(); }
  void hide() { active = false; setVisible(false); }
  void show(int animation) {
    mModel->getAnmDirector()->play(animation, ZERO, 1.0f);
    mModel->getAnmDirector()->play(animation + 2, ZERO, 1.0f);
    active = true;
    setVisible(true);
  }
};

class K_truck_light : public ObjectCollidable {
public:
  K_truck_light(const Vector3f& scale) : ObjectCollidable("K_truck_light\0\0\0\0\0\0", lbl_802A4100, lbl_802A4148, scale, 0), active(false), index(-1) {}
  ~K_truck_light() override {}
  u16 getId() const override { return 1; }
  u32 getPropertiesBitfield() override { return 1; }
  const char* getBrresName() const override { return "K_truck"; }
  const char* getSubFileName() const override { return "K_truck_light\0\0"; }
  void loadRoute() override {}
  void loadCollision() override {}
  void loadAnimations() override {
    static const char name0[20] = "K_truck_light_right";
    static const char name1[20] = "K_truck_light_left";
    static const char name2[20] = "K_truck_light_right";
    static const char name3[20] = "K_truck_light_left";
    const char* names[] = {name0, name1, name2, name3};
    AnmType types[] = {ANM_TYPE_TEX_PAT, ANM_TYPE_TEX_PAT, ANM_TYPE_TEX_SRT, ANM_TYPE_TEX_SRT};
    linkAnimations(names, types, 4, nullptr);
  }
  virtual u32 getAnimationCount() { return 4; }

  bool active;
  int index;
  void release() { index = -1; hide(); }
  void hide() { active = false; setVisible(false); }
  void show(int animation) {
    mModel->getAnmDirector()->play(animation, ZERO, 1.0f);
    mModel->getAnmDirector()->play(animation + 2, ZERO, 1.0f);
    active = true;
    setVisible(true);
  }
};

extern "C" {
void fn_1_1C2D08(HighwayManager*) NEVER_INLINE;
void fn_1_1C9650(TrafficVehicle*);
void open__12ObjStickLiftFv(ObjectCollidable*);
void fn_1_1C7BA4(TrafficVehicle*);
void fn_1_1C7AF0(TrafficVehicle*);
}

HighwayManager::HighwayManager()
    : ObjectCollidable("HighwayManager", lbl_802A4100, lbl_802A4148, Vector3f(1.0f,1.0f,1.0f), 0) {
  playerCount = System::RaceConfig::spInstance->mRaceScenario.mPlayerCount;
  int count = MapObjManager::spInstance->getManagedObjectCount();
  carCount = 0;
  truckCount = 0;
  signCount = 0;
  bombCount = 0;
  for (int i = 0; i < count; i++) {
    const char* name = MapObjManager::spInstance->getManagedObject(i)->getName();
    if (!strcmp(name, "car_body")) carCount++;
    else if (!strcmp(name, "kart_truck")) truckCount++;
    else if (!strcmp(name, "Ksticketc")) signCount++;
    else if (!strcmp(name, "K_bomb_car")) bombCount++;
  }
  registeredCars = 0;
  registeredTrucks = 0;
  registeredBombs = 0;
  registeredSigns = 0;
  for (int i = 0; i < count; i++) {
    Object* object = MapObjManager::spInstance->getManagedObject(i);
    const char* name = object->getName();
    if (!strcmp(name, "car_body")) {
      if (registeredCars == 0) {
        cars = new TrafficVehicle*[carCount];
        cars[registeredCars] = (TrafficVehicle*)object;
      } else {
        cars[registeredCars] = (TrafficVehicle*)object;
      }
      registeredCars++;
    } else if (!strcmp(name, "kart_truck")) {
      if (registeredTrucks == 0) {
        trucks = new TrafficVehicle*[truckCount];
        trucks[registeredTrucks] = (TrafficVehicle*)object;
      } else {
        trucks[registeredTrucks] = (TrafficVehicle*)object;
      }
      registeredTrucks++;
    } else if (!strcmp(name, "K_bomb_car")) {
      if (registeredBombs == 0) {
        bombs = new TrafficVehicle*[bombCount];
        bombs[registeredBombs] = (TrafficVehicle*)object;
      } else {
        bombs[registeredBombs] = (TrafficVehicle*)object;
      }
      registeredBombs++;
    } else if (!strcmp(name, "Ksticketc")) {
      if (registeredSigns == 0) {
        signs = new ObjectCollidable*[signCount];
        signs[registeredSigns] = (ObjectCollidable*)object;
      } else {
        signs[registeredSigns] = (ObjectCollidable*)object;
      }
      registeredSigns++;
    }
  }
  vehicleCount = carCount + truckCount + bombCount;
  vehicles = new TrafficVehicle*[vehicleCount];
  for (int i = 0; i < carCount; i++) vehicles[i] = cars[i];
  for (int i = 0; i < truckCount; i++) vehicles[i + carCount] = trucks[i];
  for (int i = 0; i < bombCount; i++) {
    vehicles[i + carCount + truckCount] = bombs[i];
  }
  for (int i = 0; i < vehicleCount; i++) vehicles[i]->manager = this;
  hitTimers = new int[System::RaceConfig::spInstance->mRaceScenario.mPlayerCount];
  u16 n0 = RailManager::sInstance->getRail(0)->getPointCount();
  u16 n1 = RailManager::sInstance->getRail(1)->getPointCount();
  nearRoute0 = new u16[n0];
  nearRoute1 = new u16[n1];
  fn_1_1C2D08(this);
  tireCount = 8;
  carTires = new K_car_tire*[tireCount];
  truckTires = new K_truck_tire*[tireCount];
  for (int i = 0; i < tireCount; i++) {
    carTires[i] = new K_car_tire(cars[0]->mScale);
    carTires[i]->init();
    truckTires[i] = new K_truck_tire(trucks[0]->mScale);
    truckTires[i]->init();
  }
  lightCount = 8;
  carLights = new K_car_light*[lightCount];
  truckLights = new K_truck_light*[lightCount];
  for (int i = 0; i < lightCount; i++) {
    carLights[i] = new K_car_light(cars[0]->mScale);
    carLights[i]->init();
    truckLights[i] = new K_truck_light(trucks[0]->mScale);
    truckLights[i]->init();
  }
}

HighwayManager::~HighwayManager() {
  delete[] carTires;
  carTires = nullptr;
  delete[] truckTires;
  truckTires = nullptr;
  delete[] carLights;
  carLights = nullptr;
  delete[] truckLights;
  truckLights = nullptr;
  delete[] cars;
  cars = nullptr;
  delete[] trucks;
  trucks = nullptr;
  delete[] bombs;
  bombs = nullptr;
  delete[] signs;
  signs = nullptr;
  delete[] vehicles;
  vehicles = nullptr;
}

static inline float distanceSquared(const Vector3f& a, const Vector3f& b) {
  float x = a.x - b.x, y = a.y - b.y, z = a.z - b.z;
  return z*z + (x*x + y*y);
}

extern "C" void fn_1_1C2D08(HighwayManager* self) {
  int n0 = RailManager::sInstance->getRail(0)->getPointCount();
  int n1 = RailManager::sInstance->getRail(1)->getPointCount();
  if (n0 >= n1) self->maxPoints = n0;
  else self->maxPoints = n1;
  self->searchRange = 20;
  for (int i = 0; i < n0; i++) {
    int closest = -1;
    float best = 100000000.0f;
    for (int j = self->maxPoints - i - self->searchRange; j < self->maxPoints - i + self->searchRange; j++) {
      int point = j;
      if (point < 0) point += n1;
      if (point >= n1) point -= n1;
      float dist = distanceSquared(RailManager::sInstance->getRail(0)->getPointPos(i),
                                   RailManager::sInstance->getRail(1)->getPointPos(point));
      if (dist <= best) {
        best = dist;
        closest = point;
      }
    }
    self->nearRoute0[i] = closest;
  }
  for (int i = 0; i < n1; i++) {
    int closest = -1;
    float best = 100000000.0f;
    for (int j = self->maxPoints - i - self->searchRange; j < self->maxPoints - i + self->searchRange; j++) {
      int point = j;
      if (point < 0) point += n0;
      if (point >= n0) point -= n0;
      float dist = distanceSquared(RailManager::sInstance->getRail(1)->getPointPos(i),
                                   RailManager::sInstance->getRail(0)->getPointPos(point));
      if (dist <= best) {
        best = dist;
        closest = point;
      }
    }
    self->nearRoute1[i] = closest;
  }
}

void HighwayManager::onStart() {
  for (int i = 0; i < lightCount; i++) {
    carLights[i]->hide();
    truckLights[i]->hide();
  }
  for (int i = 0; i < playerCount; i++) hitTimers[i] = 600;
  drawDistance = 10000.0f;
  drawDistanceSquared = drawDistance * drawDistance;
  for (int i = 0; i < signCount; i++) signs[i]->updateCollision();
}

struct TrafficBarrier : ObjectCollidable { int state; };
extern "C" void updateCollision__12ObjStickLiftFv(TrafficBarrier* barrier) {
  if (!barrier->state) barrier->ObjectCollidable::updateCollision();
}

extern "C" {
void fn_1_1C3598(HighwayManager*);
void fn_1_1C38E8(HighwayManager*);
void fn_1_1C3AA8(HighwayManager*);
void fn_1_1C3C68(HighwayManager*) NEVER_INLINE;
void fn_1_1C3FA8(HighwayManager*) NEVER_INLINE;
void fn_1_1C42E8(HighwayManager*, int) NEVER_INLINE;
void fn_1_1C457C(HighwayManager*, int) NEVER_INLINE;
void fn_1_1C4810(HighwayManager*, int);
void fn_1_1C4964(HighwayManager*, int);
int fn_1_1C4AB8(HighwayManager*);
int fn_1_1C4B00(HighwayManager*);
int fn_1_1C4B48(HighwayManager*);
int fn_1_1C4B90(HighwayManager*);
int fn_1_1C4BD8(HighwayManager*, int);
int fn_1_1C4C20(HighwayManager*, int);
int fn_1_1C4C68(HighwayManager*, int);
int fn_1_1C4CB0(HighwayManager*, int);
void fn_1_1C4CF8(HighwayManager*) NEVER_INLINE;
void fn_1_1C4E14(HighwayManager*) NEVER_INLINE;
void fn_1_1C4F2C(HighwayManager*);
void fn_1_1C5108(HighwayManager*, TrafficVehicle*);
bool fn_1_1C51EC(HighwayManager*, TrafficVehicle*, TrafficVehicle*);
void fn_1_1C5238(HighwayManager*, TrafficVehicle*);
bool fn_1_1C534C(HighwayManager*, TrafficVehicle*, TrafficVehicle*) NEVER_INLINE;
}

void HighwayManager::update() {
  fn_1_1C3598(this);
  fn_1_1C4CF8(this);
  fn_1_1C4E14(this);
  fn_1_1C4F2C(this);
}

extern "C" void fn_1_1C3598(HighwayManager* self) {
  fn_1_1C38E8(self);
  fn_1_1C3AA8(self);
  fn_1_1C3C68(self);
  fn_1_1C3FA8(self);
}

extern "C" void fn_1_1C38E8(HighwayManager* self) {
  for (int i = 0; i < self->carCount; i++) {
    if (!self->cars[i]->getClipInfo()->isClipped()) {
      fn_1_1C42E8(self, i);
      fn_1_1C4810(self, i);
    }
  }
}

extern "C" void fn_1_1C3AA8(HighwayManager* self) {
  for (int i = 0; i < self->truckCount; i++) {
    if (!self->trucks[i]->getClipInfo()->isClipped()) {
      fn_1_1C457C(self, i);
      fn_1_1C4964(self, i);
    }
  }
}

extern "C" void fn_1_1C3C68(HighwayManager* self) {
  for (int i = 0; i < self->lightCount; i++) {
    if (self->carLights[i]->active) {
      EGG::Matrix34f matrix = self->cars[self->carLights[i]->index]->getTransform();
      self->carLights[i]->setTransformAndPosition(matrix);
      float dist = self->cars[self->carLights[i]->index]->distanceSquared;
      if (dist > self->drawDistanceSquared || dist < ZERO) {
        self->carLights[i]->release();
      }
    }
    if (self->truckLights[i]->active) {
      EGG::Matrix34f matrix = self->trucks[self->truckLights[i]->index]->getTransform();
      self->truckLights[i]->setTransformAndPosition(matrix);
      float dist = self->trucks[self->truckLights[i]->index]->distanceSquared;
      if (dist > self->drawDistanceSquared || dist < ZERO) {
        self->truckLights[i]->release();
      }
    }
  }
}

extern "C" void fn_1_1C3FA8(HighwayManager* self) {
  for (int i = 0; i < self->tireCount; i++) {
    if (self->carTires[i]->active) {
      EGG::Matrix34f matrix = self->cars[self->carTires[i]->index]->getTransform();
      self->carTires[i]->setTransformAndPosition(matrix);
      float dist = self->cars[self->carTires[i]->index]->distanceSquared;
      if (dist > self->drawDistanceSquared || dist < ZERO) {
        self->carTires[i]->release();
      }
    }
    if (self->truckTires[i]->active) {
      EGG::Matrix34f matrix = self->trucks[self->truckTires[i]->index]->getTransform();
      self->truckTires[i]->setTransformAndPosition(matrix);
      float dist = self->trucks[self->truckTires[i]->index]->distanceSquared;
      if (dist > self->drawDistanceSquared || dist < ZERO) {
        self->truckTires[i]->release();
      }
    }
  }
}

extern "C" void fn_1_1C42E8(HighwayManager* self, int index) {
  int slot = fn_1_1C4AB8(self);
  if (slot == -1) return;
  if (self->cars[index]->state == 0) {
    if (fn_1_1C4BD8(self, index) == -1) {
      self->carLights[slot]->index = index;
      self->carLights[slot]->show(1);
    }
  } else if (self->cars[index]->state == 1) {
    if (fn_1_1C4BD8(self, index) == -1) {
      self->carLights[slot]->index = index;
      self->carLights[slot]->show(0);
    }
  }
  if (self->cars[index]->state == 2) {
    int current = fn_1_1C4BD8(self, index);
    if (current != -1) {
      self->carLights[current]->release();
    }
  }
}

extern "C" void fn_1_1C457C(HighwayManager* self, int index) {
  int slot = fn_1_1C4B00(self);
  if (slot == -1) return;
  if (self->trucks[index]->state == 0) {
    if (fn_1_1C4C20(self, index) == -1) {
      self->truckLights[slot]->index = index;
      self->truckLights[slot]->show(1);
    }
  } else if (self->trucks[index]->state == 1) {
    if (fn_1_1C4C20(self, index) == -1) {
      self->truckLights[slot]->index = index;
      self->truckLights[slot]->show(0);
    }
  }
  if (self->trucks[index]->state == 2) {
    int current = fn_1_1C4C20(self, index);
    if (current != -1) {
      self->truckLights[current]->release();
    }
  }
}

extern "C" void fn_1_1C4810(HighwayManager* self, int index) {
  int slot = fn_1_1C4B48(self);
  if (slot == -1) return;
  float distance = self->cars[index]->distanceSquared;
  bool nearby = distance <= self->drawDistanceSquared && distance > ZERO;
  bool available = fn_1_1C4C68(self, index) == -1;
  if (nearby && available) {
    self->carTires[slot]->index = index;
    self->carTires[slot]->show(0);
  }
}

extern "C" void fn_1_1C4964(HighwayManager* self, int index) {
  int slot = fn_1_1C4B90(self);
  if (slot == -1) return;
  float distance = self->trucks[index]->distanceSquared;
  bool nearby = distance <= self->drawDistanceSquared && distance > ZERO;
  bool available = fn_1_1C4CB0(self, index) == -1;
  if (nearby && available) {
    self->truckTires[slot]->index = index;
    self->truckTires[slot]->show(0);
  }
}

extern "C" int fn_1_1C4AB8(HighwayManager* self) {
  for (int i = 0; i < self->lightCount; i++) {
    if (!self->carLights[i]->active) return i;
  }
  return -1;
}

extern "C" int fn_1_1C4B00(HighwayManager* self) {
  for (int i = 0; i < self->lightCount; i++) {
    if (!self->truckLights[i]->active) return i;
  }
  return -1;
}

extern "C" int fn_1_1C4B48(HighwayManager* self) {
  for (int i = 0; i < self->tireCount; i++) {
    if (!self->carTires[i]->active) return i;
  }
  return -1;
}

extern "C" int fn_1_1C4B90(HighwayManager* self) {
  for (int i = 0; i < self->tireCount; i++) {
    if (!self->truckTires[i]->active) return i;
  }
  return -1;
}

extern "C" int fn_1_1C4BD8(HighwayManager* self, int index) {
  for (int i = 0; i < self->lightCount; i++) {
    if (index == self->carLights[i]->index) return i;
  }
  return -1;
}

extern "C" int fn_1_1C4C20(HighwayManager* self, int index) {
  for (int i = 0; i < self->lightCount; i++) {
    if (index == self->truckLights[i]->index) return i;
  }
  return -1;
}

extern "C" int fn_1_1C4C68(HighwayManager* self, int index) {
  for (int i = 0; i < self->tireCount; i++) {
    if (index == self->carTires[i]->index) return i;
  }
  return -1;
}

extern "C" int fn_1_1C4CB0(HighwayManager* self, int index) {
  for (int i = 0; i < self->tireCount; i++) {
    if (index == self->truckTires[i]->index) return i;
  }
  return -1;
}

extern "C" void fn_1_1C4CF8(HighwayManager* self) {
  for (int player = 0; player < self->playerCount; player++) {
    for (int i = 0; i < self->vehicleCount; i++) {
      if (self->vehicles[i]->hitPlayer[player] && self->hitTimers[player] >= 200) self->hitTimers[player] = 0;
    }
  }
  for (int i = 0; i < self->vehicleCount; i++) fn_1_1C9650(self->vehicles[i]);
  for (int i = 0; i < self->playerCount; i++) {
    self->hitTimers[i]++;
    if (self->hitTimers[i] > 600) self->hitTimers[i] = 600;
  }
}

extern "C" void fn_1_1C4E14(HighwayManager* self) {
  for (int i = 0; i < self->vehicleCount; i++) {
    if (self->vehicles[i]->active) {
      self->vehicles[i]->updateCollision();
      for (int j = 0; j < self->signCount; j++) {
        Vector3f distance = lbl_802A4100;
        if (self->vehicles[i]->type == 2 && !self->vehicles[i]->canCollide) return;
        if (self->vehicles[i]->checkCollision(self->signs[j]->getCollision(), distance)) open__12ObjStickLiftFv(self->signs[j]);
      }
    }
  }
}

extern "C" void fn_1_1C4F2C(HighwayManager* self) {
  for (int i = 0; i < self->bombCount; i++) {
    if (self->bombs[i]->exploding) {
      fn_1_1C5108(self, self->bombs[i]);
      fn_1_1C5238(self, self->bombs[i]);
    }
  }
}

static inline void hitVehicle(TrafficVehicle* car) {
  if (car->type == 2) fn_1_1C7BA4(car);
  else fn_1_1C7AF0(car);
}

extern "C" void fn_1_1C5108(HighwayManager* self, TrafficVehicle* bomb) {
  for (int i = 0; i < self->vehicleCount; i++) {
    if (!self->vehicles[i]->hit && fn_1_1C51EC(self,bomb,self->vehicles[i])) hitVehicle(self->vehicles[i]);
  }
}

extern "C" bool fn_1_1C51EC(HighwayManager*, TrafficVehicle* bomb, TrafficVehicle* other) {
  if (bomb == other) return false;
  if (bomb->mRail->mRailIdx != other->mRail->mRailIdx) return false;
  float startT = bomb->startT;
  float endT = bomb->endT;
  return other->mRail->isInRange(bomb->startPoint, startT, bomb->endPoint, endT);
}

extern "C" void fn_1_1C5238(HighwayManager* self, TrafficVehicle* bomb) {
  for (int i = 0; i < self->vehicleCount; i++) {
    if (self->vehicles[i]->hit || !fn_1_1C534C(self,bomb,self->vehicles[i])) continue;
    if (distanceSquared(bomb->explosion, self->vehicles[i]->mPosition) <= 1.4f * (bomb->radius * bomb->radius))
      hitVehicle(self->vehicles[i]);
  }
}

extern "C" bool fn_1_1C534C(HighwayManager* self, TrafficVehicle* bomb, TrafficVehicle* other) {
  if (bomb == other) return false;
  Field::RailInterpolator* route = bomb->mRail;
  if (route->mRailIdx == other->mRail->mRailIdx) return false;
  u16 start, end;
  if (route->mRailIdx == 0) {
    start = self->nearRoute0[route->mCurrPointIdx];
    end = self->nearRoute0[route->mNextPointIdx];
    start -= 2;
    if (start == -1) start = RailManager::sInstance->getRail(1)->getPointCount() - 1;
    else if (start == -2) start = RailManager::sInstance->getRail(1)->getPointCount() - 2;
    end += 2;
    if (end == RailManager::sInstance->getRail(1)->getPointCount()) end = 0;
    else if (end == RailManager::sInstance->getRail(1)->getPointCount() + 1) end = 1;
  } else {
    start = self->nearRoute1[route->mCurrPointIdx];
    end = self->nearRoute1[route->mNextPointIdx];
    start -= 2;
    if (start <= -1) start = RailManager::sInstance->getRail(0)->getPointCount() - 1;
    end += 2;
    if (end >= RailManager::sInstance->getRail(0)->getPointCount()) end = 0;
  }
  return other->mRail->isInRange(start, ZERO, end, ZERO);
}

} // namespace Objects
