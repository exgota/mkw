// A hidden leader follows the rail. Each gull steers toward the flock's center.
#include "geo/ObjectCollidable.hpp"
#include "model/AnmDirector.hpp"
#include "field/CourseModel.hpp"

struct Flock;
struct Bird : ObjectCollidable {
  EGG::Vector3f direction;
  Flock* flock;
};
struct Gull : Bird {
  s32 index;
  EGG::Vector3f velocity;
  f32 speed;
};

struct SubObjectArray {
  virtual ~SubObjectArray();
  virtual void allocate(s32, int);
  virtual void allocateOnHeap(s32, void*);
  virtual void initialize(void*);
  virtual void outOfBounds();
  s32 count;
  Gull** objects;
  Gull*& at(int i) {
    bool valid = i >= 0 && i < count;
    if (!valid) outOfBounds();
    return objects[i];
  }
};

struct Flock : ObjectCollidable {
  Bird* leader;
  SubObjectArray gulls;
  int count;
};

extern "C" {
extern void* lbl_1_data_1E1F8[];
extern void* lbl_1_data_1E2E4[];
extern void* lbl_1_data_1E018[];
extern void* lbl_1_data_1E108[];
extern void* lbl_1_data_1DF28[];
extern f32 lbl_1_data_1DF18, lbl_1_data_1DF1C, lbl_1_data_1DF20, lbl_1_data_1DF24;
extern EGG::Vector3f VEC_INFINITY;
extern u32* const lbl_1_rodata_16FAC;
void __ct__16ObjectCollidableFRCQ26System13MapdataGeoObjPCc(void*, const System::MapdataGeoObj&, const char*);
void* __nw__FUl(u32);
void __dl__FPv(void*);
void __dla__FPv(void*);
Bird* fn_1_26BF40(Bird*, const System::MapdataGeoObj&, Flock*);
Gull* fn_1_26C1CC(Gull*, const System::MapdataGeoObj&, Flock*, int);

static inline Gull* createGull(const System::MapdataGeoObj& gobj, Flock* flock, int index) {
  Gull* gull = (Gull*)__nw__FUl(sizeof(Gull));
  if (gull) fn_1_26C1CC(gull, gobj, flock, index);
  return gull;
}

static inline Bird* createLeader(const System::MapdataGeoObj& gobj, Flock* flock) {
  Bird* leader = (Bird*)__nw__FUl(sizeof(Bird));
  if (leader) fn_1_26BF40(leader, gobj, flock);
  return leader;
}

Flock* __ct__10ObjSeagullFRCQ26System13MapdataGeoObj(Flock* self, const System::MapdataGeoObj& gobj) {
  0.0f;
  __ct__16ObjectCollidableFRCQ26System13MapdataGeoObjPCc(self, gobj, "Manager");
  *(void***)self = lbl_1_data_1E1F8;
  self->gulls.count = 0;
  *(void***)&self->gulls = lbl_1_data_1E2E4;
  self->gulls.objects = nullptr;
  Bird* leader = createLeader(gobj, self);
  self->leader = leader;
  leader->init();
  int count = 5;
  if (self->mGobj->getSetting(1)) count = self->mGobj->getSetting(1);
  self->count = count;
  self->gulls.allocate(count, 0);
  for (int i = 0; i < self->count; ++i) {
    Gull* gull = createGull(gobj, self, i);
    self->gulls.at(i) = gull;
    self->gulls.at(i)->init();
  }
  return self;
}

static inline void loadAnimation(Bird* self) {
  static const char flying[] __attribute__((aligned(4))) = "flying";
  const char* names[] = {flying};
  AnmType types[] = {ANM_TYPE_CHR};
  u8 blends[] = {1};
  self->linkAnimations(names, types, 1, blends);
}

SubObjectArray* fn_1_26BB90(SubObjectArray* self, int release) {
  if (self) {
    *(void***)self = lbl_1_data_1E2E4;
    if (self->objects) {
      __dla__FPv(self->objects);
      self->objects = nullptr;
    }
    if (release > 0) __dl__FPv(self);
  }
  return self;
}

void fn_1_26BC08() {}
void fn_1_26BC0C() {}
void fn_1_26BC10() {}

void fn_1_26BC14(Flock* self) {
  for (int i = 0; i < self->count; ++i) {
    EGG::Vector3f first = self->gulls.at(i)->mPosition;
    for (int j = i + 1; j < self->count; ++j) {
      EGG::Vector3f second = self->gulls.at(j)->mPosition;
      EGG::Vector3f delta = VEC3_sub(first, second);
      f32 distance = EGG::Math<float>::sqrt(delta.squaredLength());
      if (distance < lbl_1_data_1DF18) {
        delta.normalise();
        EGG::Vector3f separation = Vec3_scale(delta, lbl_1_data_1DF18 - distance);
        EGG::Vector3f pos = VEC3_sub(second, separation);
        self->gulls.at(j)->setPosition(pos);
      }
    }
  }
}

Bird* fn_1_26BE1C(Bird* self, const System::MapdataGeoObj& gobj, Flock* flock) {
  __ct__16ObjectCollidableFRCQ26System13MapdataGeoObjPCc(self, gobj, nullptr);
  *(void***)self = lbl_1_data_1E108;
  self->flock = flock;
  return self;
}

void fn_1_26BE6C(Bird* self) {
  self->direction.set(0.0f, 0.0f, 1.0f);
  self->mModel->mAnmDirector->play(0, 0.0f, 1.0f);
  int frames = self->mModel->mAnmDirector->getActive(ANM_TYPE_CHR)->getFrameCount();
  f32 frame = System::RaceManager::spInstance->random1->nextF32(frames);
  self->mModel->mAnmDirector->play(0, frame, 1.0f);
}

void fn_1_26BF38() {}
void fn_1_26BF3C() {}

Bird* fn_1_26BF40(Bird* self, const System::MapdataGeoObj& gobj, Flock* flock) {
  fn_1_26BE1C(self, gobj, flock);
  *(void***)self = lbl_1_data_1E018;
  return self;
}

void* fn_1_26BF90(void* self, int release) {
  if (self && release > 0) __dl__FPv(self);
  return self;
}

void fn_1_26BFD0(Bird* self) {
  fn_1_26BE6C(self);
  self->mRail->init(0.0f, 0);
  self->mRail->calc();
  const EGG::Vector3f& pos = self->mRail->getCurPos();
  self->setPosition(pos.x, pos.y, pos.z);
  self->mRail->setSpeed(self->mGobj->getSetting(0));
  self->setVisible(false);
  self->linkSound(0);
}

void fn_1_26C14C() {}

void fn_1_26C150(Bird* self) {
  self->mRail->calc();
  const EGG::Vector3f& pos = self->mRail->getCurPos();
  self->setPosition(pos.x, pos.y, pos.z);
  self->holdSoundLimited(0x240, 0.0f);
}

void fn_1_26C1C8() {}

Gull* fn_1_26C1CC(Gull* self, const System::MapdataGeoObj& gobj, Flock* flock, int index) {
  fn_1_26BE1C(self, gobj, flock);
  *(void***)self = lbl_1_data_1DF28;
  self->index = index;
  return self;
}

void fn_1_26C22C(Gull* self) {
  fn_1_26BE6C(self);
  self->velocity = Vec3_scale(self->flock->leader->direction, self->mGobj->getSetting(0));
  self->speed = self->mGobj->getSetting(0);

  EGG::Vector3f offset(
      (System::RaceManager::spInstance->random1->nextF32(lbl_1_data_1DF20) - lbl_1_data_1DF20 / 2.0f),
      (System::RaceManager::spInstance->random1->nextF32(lbl_1_data_1DF20) - lbl_1_data_1DF20 / 2.0f),
      (System::RaceManager::spInstance->random1->nextF32(lbl_1_data_1DF20) - lbl_1_data_1DF20 / 2.0f));
  self->setPosition(Vec3_add(self->flock->leader->mPosition, offset));
}

void fn_1_26C438() {}
void fn_1_26C540(Gull*) NEVER_INLINE;
void fn_1_26C7A0(Gull*);
void fn_1_26C800(Gull*);

void fn_1_26C43C(Gull* self) {
  fn_1_26C540(self);
  fn_1_26C7A0(self);
  fn_1_26C800(self);
}

void fn_1_26C540(Gull* self) {
  EGG::Vector3f center;
  int count = 0;
  ++count; // Include the leader.
  center = self->flock->leader->mPosition;
  for (int i = 0; i < self->flock->count; ++i) {
    if (i != self->index) {
      center += self->flock->gulls.at(i)->mPosition;
      ++count;
    }
  }
  if (count) {
    f32 inverse = 1.0f / count;
    center *= inverse;
  }
  EGG::Vector3f steer = VEC3_sub(center, self->mPosition);
  steer.normalise();
  steer *= lbl_1_data_1DF1C;
  self->velocity += steer;
  if (EGG::Math<float>::sqrt(self->velocity.squaredLength()) > self->speed * lbl_1_data_1DF24) {
    self->velocity.normalise();
    self->velocity *= self->speed * lbl_1_data_1DF24;
  }
  self->setPosition(Vec3_add(self->mPosition, self->velocity));
}

void fn_1_26C7A0(Gull* self) {
  EGG::Vector3f direction = self->velocity;
  direction.y = 0.0f;
  direction.normalise();
  self->setUpVector(direction);
}

void fn_1_26C800(Gull* self) {
  Field::ColInfo info;
  f32 radius = 100.0f;
  if (Field::CourseModel::spInstance->checkSphereFull(self->mPosition, VEC_INFINITY, 0x20e80fff,
                                                      &info, lbl_1_rodata_16FAC, radius, 0))
    self->setPosition(Vec3_add(self->mPosition, info.tangentOff));
}

static inline void linkAll(Bird* self) { loadAnimation(self); }
void fn_1_26C8C4(Bird* self) { linkAll(self); }
int fn_1_26C918() { return 1; }

int fn_1_26C920() { return 1; }

void fn_1_26C928() {}

void fn_1_26C92C() {}

void fn_1_26C930() {}

void fn_1_26C934() {}

void fn_1_26C938() {}

void fn_1_26C93C() {}

int fn_1_26C940() { return 1; }
void* __nwa__FUl(u32);
extern void* sCurrentHeap__Q23EGG4Heap;
void* __nwa__FUlPQ23EGG4Heapi(u32, void*, int);
void __dl__FPv(void*);

void fn_1_26C948(SubObjectArray* self, u32 count) {
  self->count = count;
  self->objects = (Gull**)__nwa__FUl(count * sizeof(void*));
  self->initialize(nullptr);
}

void fn_1_26C998(SubObjectArray* self, u32 count, void* heap) {
  self->count = count;
  if (!heap) heap = sCurrentHeap__Q23EGG4Heap;
  self->objects = (Gull**)__nwa__FUlPQ23EGG4Heapi(self->count * sizeof(void*), heap, 4);
  self->initialize(heap);
}

void fn_1_26CA10() {}

Flock* fn_1_26CA14(Flock* self, int release) {
  if (self) {
    fn_1_26BB90(&self->gulls, 0);
    if (release > 0) __dl__FPv(self);
  }
  return self;
}
void* fn_1_26CA94(void* self, int release) {
  if (self && release > 0) __dl__FPv(self);
  return self;
}

void* fn_1_26CAD4(void* self, int release) {
  if (self && release > 0) __dl__FPv(self);
  return self;
}
}
