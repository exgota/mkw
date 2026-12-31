// Blocks that stand on the course and can be driven on. Class layout from Pulsar (Objects/KCL/Airblock.hpp).
#pragma legacy_struct_alignment off
#include <egg/math/eggMath.hpp>

#include "field/KCollision.hpp"
#include "field/ObjectCollisionBox.hpp"
#include "field/ObjectCollisionSphere.hpp"
#include "geo/ObjDrivable.hpp"

extern "C" const EGG::Vector3f lbl_802A4100; // zero
extern "C" void makeT__Q23EGG9Matrix34fFRCQ23EGG8Vector3f(EGG::Matrix34f* mtx, const EGG::Vector3f& translation);

static f32 sAirblockSize = 100.0f;

static inline u32 typeBit(Field::KColType type) { return 1 << type; }

// What the four kinds of checks do with a hit
struct PartialInfo {
  static void update(Field::ColInfoPartial* colInfo, f32 depth, const EGG::Vector3f& offset, const EGG::Vector3f& normal, Field::KColType type) {
    nw4r::math::VEC3Minimize(&colInfo->bboxLow, &colInfo->bboxLow, &offset);
    nw4r::math::VEC3Maximize(&colInfo->bboxHigh, &colInfo->bboxHigh, &offset);
  }
};
struct FullInfo {
  static void update(Field::ColInfoPartial* colInfo, f32 depth, const EGG::Vector3f& offset, const EGG::Vector3f& normal, Field::KColType type) {
    static_cast<Field::ColInfo*>(colInfo)->update(depth, offset, normal, typeBit(type));
  }
};
struct MaskOutput {
  static void addType(f32 depth, u32* typeMaskOut, Field::KColType type) { *typeMaskOut |= typeBit(type); }
};
struct EntryOutput {
  static void addType(f32 depth, u32* typeMaskOut, Field::KColType type) { Field::pushCollisionEntry(depth, typeMaskOut, typeBit(type), type); }
};
struct PartialCheck : PartialInfo, MaskOutput {};
struct PartialPushCheck : PartialInfo, EntryOutput {};
struct FullCheck : FullInfo, MaskOutput {};
struct FullPushCheck : FullInfo, EntryOutput {};

class ObjAirblock : public GeoObj::ObjDrivable {
public:
  explicit ObjAirblock(const System::MapdataGeoObj& gobj);
  ObjAirblock(const EGG::Vector3f& position, const EGG::Vector3f& rotation, const EGG::Vector3f& scale, bool isSolid);
  virtual ~ObjAirblock() {}

  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual void update() {}
  virtual bool checkPointFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut) {
    return check<FullPushCheck>(pos, prevPos, 0.0f, typeMask, colInfo, typeMaskOut, 0);
  }
  virtual bool checkPointFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut) {
    return check<FullCheck>(pos, prevPos, 0.0f, typeMask, colInfo, typeMaskOut, 0);
  }
  virtual bool checkPointPartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut) {
    return check<PartialPushCheck>(pos, prevPos, 0.0f, typeMask, colInfo, typeMaskOut, 0);
  }
  virtual bool checkPointPartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut) {
    return check<PartialCheck>(pos, prevPos, 0.0f, typeMask, colInfo, typeMaskOut, 0);
  }
  virtual bool checkSphereFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) {
    return check<FullPushCheck>(pos, prevPos, radius, typeMask, colInfo, typeMaskOut, start);
  }
  virtual bool checkSphereFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) {
    return check<FullCheck>(pos, prevPos, radius, typeMask, colInfo, typeMaskOut, start);
  }
  virtual bool checkSpherePartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start) {
    return check<PartialPushCheck>(pos, prevPos, radius, typeMask, colInfo, typeMaskOut, start);
  }
  virtual bool checkSpherePartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start) {
    return check<PartialCheck>(pos, prevPos, radius, typeMask, colInfo, typeMaskOut, start);
  }
  virtual bool checkPointCachedFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut) {
    return check<FullPushCheck>(pos, prevPos, 0.0f, typeMask, colInfo, typeMaskOut, 0);
  }
  virtual bool checkPointCachedFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut) {
    return check<FullCheck>(pos, prevPos, 0.0f, typeMask, colInfo, typeMaskOut, 0);
  }
  virtual bool checkPointCachedPartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut) {
    return check<PartialPushCheck>(pos, prevPos, 0.0f, typeMask, colInfo, typeMaskOut, 0);
  }
  virtual bool checkPointCachedPartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut) {
    return check<PartialCheck>(pos, prevPos, 0.0f, typeMask, colInfo, typeMaskOut, 0);
  }
  virtual bool checkSphereCachedFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) {
    return check<FullPushCheck>(pos, prevPos, radius, typeMask, colInfo, typeMaskOut, start);
  }
  virtual bool checkSphereCachedFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) {
    return check<FullCheck>(pos, prevPos, radius, typeMask, colInfo, typeMaskOut, start);
  }
  virtual bool checkSphereCachedPartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start) {
    return check<PartialPushCheck>(pos, prevPos, radius, typeMask, colInfo, typeMaskOut, start);
  }
  virtual bool checkSphereCachedPartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start) {
    return check<PartialCheck>(pos, prevPos, radius, typeMask, colInfo, typeMaskOut, start);
  }

  virtual void onStart();
  virtual void loadCollision();
  virtual void updateCollision();
  virtual void updateCurrentCollisionScale();
  virtual f32 getCollisionDiameter() const;

private:
  template <class Check>
  bool checkBody(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start);
  template <class Check>
  bool check(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start);

  static f32 calcSize(f32 scale) { return sAirblockSize * scale; }
  void setBoxCenter(const EGG::Vector3f& center) { mBox->setCenter(Vec3_add(center, mOffset)); }
  f32 calcCenterHeight(f32 scale) { return sAirblockSize * scale - mBox->getBoundingRadius(); }

  Field::ObjectCollisionBox* mBox;       // 0xac
  Field::ObjectCollisionSphere* mSphere; // 0xb0
  Field::KColType mWallType;                     // 0xb4, KCL types of the sides and the top
  Field::KColType mFloorType;                    // 0xb8
  s32 _bc;
  s32 _c0;
  bool mIsSolid;                         // 0xc4, also found by checks for two other types
  EGG::Vector3f mOffset;                 // 0xc8
};

ObjAirblock::ObjAirblock(const System::MapdataGeoObj& gobj)
    : ObjDrivable(gobj), mWallType(Field::COL_TYPE_INVISIBLE_WALL), mFloorType(Field::COL_TYPE_PLAYER_WALL),
      _bc(0), _c0(0), mIsSolid(gobj.getSetting(0) == 1), mOffset(lbl_802A4100) {
  0.0f;
}

ObjAirblock::ObjAirblock(const EGG::Vector3f& position, const EGG::Vector3f& rotation, const EGG::Vector3f& scale,
                         bool isSolid)
    : ObjDrivable("airblock", position, rotation, scale, 0),
      mWallType(Field::COL_TYPE_INVISIBLE_WALL), mFloorType(Field::COL_TYPE_PLAYER_WALL), _bc(0), _c0(0),
      mIsSolid(isSolid), mOffset(lbl_802A4100) {}

void ObjAirblock::onStart() {
  EGG::Vector3f center(0.0f, calcCenterHeight(mScale.y), 0.0f);
  mBox->setCenter(center);
  updateMatrix();
  mBox->transform(mTransform, mScale, lbl_802A4100);
}

void ObjAirblock::loadCollision() {
  mBox = new Field::ObjectCollisionBox(sAirblockSize, 0.5 * sAirblockSize, sAirblockSize, EGG::Vector3f(0.0f, 0.0f, 0.0f));
  mSphere = new Field::ObjectCollisionSphere(1.0f, EGG::Vector3f(0.0f, 0.0f, 0.0f));
  setBoxCenter(EGG::Vector3f(0.0f, calcCenterHeight(mScale.y), 0.0f));
}

void ObjAirblock::updateCollision() {
  EGG::Vector3f center(0.0f, calcCenterHeight(mScale.y), 0.0f);
  mBox->setCenter(Vec3_add(center, mOffset));
  updateMatrix();
  mBox->transform(mTransform, mScale, lbl_802A4100);
}

void ObjAirblock::updateCurrentCollisionScale() {
  EGG::Vector3f center(0.0f, calcCenterHeight(mScale.y), 0.0f);
  mBox->setCenter(Vec3_add(center, mOffset));
  updateMatrix();
  mBox->transform(mTransform, mScale, lbl_802A4100);
}

f32 ObjAirblock::getCollisionDiameter() const {
  f32 z = mScale.z;
  f32 x = mScale.x;
  x = calcSize(x);
  z = calcSize(z);
  return x > z ? x : z;
}

template <class Check>
bool ObjAirblock::check(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start) {
  return checkBody<Check>(pos, prevPos, radius, typeMask, colInfo, typeMaskOut, start);
}

template <class Check>
bool ObjAirblock::checkBody(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start) {
  bool ret = false;
  EGG::Matrix34f mtx;
  makeT__Q23EGG9Matrix34fFRCQ23EGG8Vector3f(&mtx, pos);
  mSphere->transform(mtx, EGG::Vector3f(radius, radius, radius), lbl_802A4100);

  EGG::Vector3f distance;
  distance.setZero();
  if ((typeMask & typeBit(mWallType)) || (mIsSolid && (typeMask & KCL_TYPE_BIT(Field::COL_TYPE_ITEM_WALL)))) {
    ret = mSphere->check(*mBox, distance);
    if (ret) {
      f32 depth = EGG::Math<f32>::sqrt(distance.squaredLength());
      EGG::Vector3f normal = distance;
      normal.normalise();
      if (normal.y > 0.9f) {
        return false;
      }
      if (colInfo) {
        Check::update(colInfo, depth, distance, normal, mWallType);
        Check::update(colInfo, depth, distance, normal, Field::COL_TYPE_ITEM_WALL);
      }
      if (typeMaskOut) {
        Check::addType(depth, typeMaskOut, mWallType);
        Check::addType(depth, typeMaskOut, Field::COL_TYPE_ITEM_WALL);
      }
      return true;
    }
  }

  distance.setZero();
  if ((typeMask & typeBit(mFloorType)) || (mIsSolid && (typeMask & KCL_TYPE_BIT(Field::COL_TYPE_ITEM_ROAD)))) {
    ret = mSphere->check(*mBox, distance);
    if (ret) {
      f32 depth = EGG::Math<f32>::sqrt(distance.squaredLength());
      EGG::Vector3f normal = distance;
      normal.normalise();
      if (normal.y < 0.9f) {
        return false;
      }
      if (colInfo) {
        Check::update(colInfo, depth, distance, normal, mFloorType);
      }
      if (typeMaskOut) {
        Check::addType(depth, typeMaskOut, mFloorType);
      }
      return true;
    }
  }
  return ret;
}
