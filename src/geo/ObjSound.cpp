// Invisible object that plays a sound of the course.

#include "geo/ObjectCollidable.hpp"

/// Sound actor for one of the ambient sounds of a course.
class CourseSoundActor {
public:
  CourseSoundActor();
  virtual ~CourseSoundActor();
  virtual void vf0c();
  virtual void vf10();
  virtual void vf14();
  virtual void vf18();
  virtual void vf1c();
  virtual void vf20();
  virtual void vf24();
  virtual void vf28();
  virtual void vf2c();
  virtual void vf30();
  virtual void vf34();
  virtual void vf38();
  virtual void vf3c();
  virtual void vf40();
  virtual void vf44();
  virtual void vf48();
  virtual void vf4c();
  virtual void vf50();
  virtual void vf54();
  virtual void vf58();
  virtual void vf5c();
  virtual void vf60();
  virtual void vf64();
  virtual void vf68();
  virtual void vf6c();
  virtual void vf70();
  virtual void vf74();
  virtual void vf78();
  virtual void vf7c();
  virtual void vf80();
  virtual void vf84();
  virtual void vf88();
  virtual void vf8c();
  virtual void vf90();
  virtual void vf94();
  virtual void vf98();
  virtual void vf9c();
  virtual void vfa0();
  virtual void vfa4();
  virtual void vfa8();
  virtual void vfac();
  virtual void vfb0();
  virtual void vfb4();
  virtual void vfb8();
  virtual void vfbc();
  virtual void vfc0();
  virtual void vfc4();
  virtual void vfc8();
  virtual void vfcc();
  virtual void vfd0();
  virtual void vfd4();
  virtual void vfd8();
  virtual void vfdc();
  virtual void vfe0();
  virtual void vfe4();
  virtual void vfe8();
  virtual void vfec();
  virtual void vff0();
  virtual void vff4();
  virtual void vff8();
  virtual void vffc();
  virtual void vf100();
  virtual void vf104();
  virtual void vf108();
  virtual void vf10c();
  virtual void vf110();
  virtual void vf114();
  virtual void vf118();
  virtual void vf11c();
  virtual void start(Object* object, u8 soundIdx); // 0x120

  u8 _04[0xb0 - 0x04];
};


class ObjSound : public ObjectCollidable {
public:
  explicit ObjSound(const System::MapdataGeoObj& gobj);
  ~ObjSound() override;

  void onStart() override;
  void update() override;
  u32 getPropertiesBitfield() override;
  void loadModels() override;
  void loadClipInfo() override;
  void loadRoute() override;
  void loadCollision() override;

  CourseSoundActor* mActor; // 0xb0
  u8 mSoundIdx;             // 0xb4, comes from the route field
};
static_assert(sizeof(ObjSound) == 0xb8);

ObjSound::ObjSound(const System::MapdataGeoObj& gobj) : ObjectCollidable(gobj) {
  0.0f; // left over from a header function
  mSoundIdx = gobj.getPathId();
  mActor = new CourseSoundActor();
}

ObjSound::~ObjSound() { delete mActor; }

void ObjSound::onStart() { mActor->start(this, mSoundIdx); }

void ObjSound::update() {}

u32 ObjSound::getPropertiesBitfield() { return PROPERTY_UPDATE; }

void ObjSound::loadClipInfo() {}

void ObjSound::loadRoute() {}

void ObjSound::loadCollision() {}

void ObjSound::loadModels() {}
