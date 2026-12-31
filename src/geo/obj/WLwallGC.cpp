// Class layouts adapted from Pulsar (MIT) via the project's course object headers.
#include "geo/ObjectCollidable.hpp"
#include "geo/ObjExternKcl.hpp"
#include "geo/obj/StatePtmfTrigger.hpp"
#include "geo/obj/ObjectUtil.hpp"

using EGG::Vector3f;
using EGG::Matrix34f;

static_assert(sizeof(Object) == 0xac);
static_assert(sizeof(ObjectCollidable) == 0xb0);

// The inline vector helpers leave these constants in each object file.
namespace Field {
__declspec(weak) Vector3f getColumn(const Matrix34f& mtx, int column) __attribute__((never_inline));
__declspec(weak) Vector3f getColumn(const Matrix34f& mtx, int column) {
    0.0f; 1.0f; 1.1920928955078125e-7f; -1.0f; 299.0f; 1.9f; 10.0f; 0.5f;
    float x = mtx.mtx[0][column];
    float y = mtx.mtx[1][column];
    float z = mtx.mtx[2][column];
    return Vector3f(x, y, z);
}
// The point at `t` on the way between two others, shared with other course objects.
__declspec(weak) Vector3f interpolate(const Vector3f& from, const Vector3f& to, float t) __attribute__((never_inline));
}
#include "field/CollisionEntries.hpp"
#include "field/CollisionInfo.hpp"
#include <egg/math/eggMath.hpp>

extern Vector3f VEC_INFINITY;
extern "C" void set__Q25Field15DrivableColInfoFPQ26GeoObj11ObjDrivableUsf(Field::DrivableColInfo*, GeoObj::ObjDrivable*, u16, float);

u8 sWallColor[8] = {0xff, 0xff, 0, 0};

namespace Objects {
class WLwallGC : public GeoObj::ObjExternKcl {
public:
    explicit WLwallGC(const System::MapdataGeoObj& gobj);
    ~WLwallGC() override;
    void onStart() override;
    u32 phase(u32 frame) const;
    const Matrix34f& getTransformAt(u32 offset) override;
    void update() override;
    void calcOtherEntityDistance(Field::DrivableColInfo* info, const Vector3f& pos) override;
    void updateOtherEntityPos(Field::DrivableColInfo* info, Vector3f& pos) override;
    bool checkSphereFullPushImpl(const Vector3f&, const Vector3f&, float, u32, Field::ColInfo*, u32*, u32) override;
    bool checkSphereCachedFullPushImpl(const Vector3f&, const Vector3f&, float, u32, Field::ColInfo*, u32*, u32) override;
    u32 getPropertiesBitfield() override;
    float getMoveRange() override;
    s32 vf11c(Field::DrivableColInfo*) override;

private:
    static u32 sCount;
    u32 mIndex, mWaitStart, mWaitEnd, mDuration, mDelay;
    u32 mDepart, mArrive, mReturn, mPeriod;
    Vector3f mStart, mEnd;
    Matrix34f mMatrix;
};
static_assert(sizeof(WLwallGC) == 0x170);
u32 WLwallGC::sCount;

WLwallGC::WLwallGC(const System::MapdataGeoObj& gobj)
    : ObjExternKcl(gobj, "\x83\x70\x83\x62\x83\x4e\x83\x93\x95\xc7") {

    mIndex = sCount;
    mWaitStart = gobj.getSetting(0);
    mWaitEnd = gobj.getSetting(1);
    u32 speed = gobj.getSetting(2);
    u32 length = gobj.getSetting(3);
    mDelay = gobj.getSetting(4);
    if (!speed) {
        mDuration = -1;
        mDepart = -1;
        mArrive = -1;
        mReturn = -1;
        mPeriod = -1;
    } else {
        mDuration = length / speed;
        mDepart = mWaitStart;
        mArrive = mDepart + mDuration;
        mReturn = mArrive + mWaitEnd;
        mPeriod = mReturn + mDuration;
    }
    mStart = mPosition;
    mEnd = VEC3_sub(mStart, Vec3_scale(Field::getColumn(getTransform(), 2), length));
    mMatrix.copyFrom(getTransform());
    ++sCount;
}

WLwallGC::~WLwallGC() { --sCount; }

void WLwallGC::onStart() {
    setPosition(mStart);
    mMatrix.copyFrom(getTransform());
    setVisible(true);
    linkSound(0);
}

u32 WLwallGC::phase(u32 frame) const {
    return (frame < mDelay ? 0 : frame - mDelay) % mPeriod;
}

const Matrix34f& WLwallGC::getTransformAt(u32 offset) {
    u32 now = System::RaceManager::spInstance->timer;
    now -= offset;
    u32 frame = (now < mDelay ? 0 : now - mDelay) % mPeriod;
    float t;
    if (frame < mDepart)
        t = 0.0f;
    else if (frame < mArrive)
        t = float(frame - mDepart) / mDuration;
    else if (frame < mReturn)
        t = 1.0f;
    else
        t = 1.0f - float(frame - mReturn) / mDuration;
    Vector3f start = mStart;
    Vector3f end = mEnd;
    Vector3f pos = Field::interpolate(start, end, t);
    mMatrix.mtx[0][3] = pos.x;
    mMatrix.mtx[1][3] = pos.y;
    mMatrix.mtx[2][3] = pos.z;
    return mMatrix;
}

} // namespace Objects
Vector3f Field::interpolate(const Vector3f& from, const Vector3f& to, float t) {
    return Vec3_add(from, Vec3_scale(VEC3_sub(to, from), t));
}
namespace Objects {

void WLwallGC::update() {
    Vector3f previous = mPosition;
    setTransformAndPosition(getTransformAt(0));
    setVelocity(VEC3_sub(mPosition, previous));
    u32 frame = System::RaceManager::spInstance->timer;
    frame = (frame < mDelay ? 0 : frame - mDelay) % mPeriod;
    if ((mDepart < frame && frame < mArrive) || (mReturn < frame && frame < mPeriod))
        holdSoundLimited(0x36c, 0.0f);
}

void WLwallGC::calcOtherEntityDistance(Field::DrivableColInfo* info, const Vector3f& pos) {
    info->distance = pos;
    info->flags |= 0x20;
}

void WLwallGC::updateOtherEntityPos(Field::DrivableColInfo* info, Vector3f& pos) {
    if (!((info->flags >> 16) & 0x8000)) {
        pos = Vec3_add(info->distance, mVelocity);
        info->distance = pos;
    }
}

bool WLwallGC::checkSphereFullPushImpl(const Vector3f& pos, const Vector3f& prev, float radius,
                                        u32 mask, Field::ColInfo* col, u32* out, u32 offset) {
    updateCollisionMatrix(offset);
    updateCollisionScale(offset);
    Field::DrivableColInfo* info = col->drivableColInfo;
    if (!info)
        return mColMgr->checkSphereFullPush(pos, prev, mask, col, out, radius);
    u32 frame = System::RaceManager::spInstance->timer;
    u32 has = info->flags & 0x100;
    u32 flags = info->flags;
    bool same = false;
    if (has && info->drivable == this)
        same = true;
    if (same) {
        u16 stamp = flags >> 16;
        if (stamp & 0x8000) {
            if (mColMgr->checkSphereFullPush(pos, VEC_INFINITY, mask, col, out, radius)) {
                info->flags |= 2;
                return true;
            }
            if ((stamp & 0x7fff) == ((frame - offset) & 0x7fff))
                info->flags |= 8;
        } else {
            info->flags |= 2;
        }
        return false;
    }
    if (has) {
        if (mColMgr->checkSphereFullPush(pos, prev, mask, col, out, radius)) {
            info->flags |= 2;
            return true;
        }
        return false;
    }
    enum { road = 0x20e80fff };
    if (mColMgr->checkSphereFullPush(pos, prev, mask, col, out, radius)) {
        if (*out & road) {
            Field::findClosestCollisionEntry(out, road);
            set__Q25Field15DrivableColInfoFPQ26GeoObj11ObjDrivableUsf(info, this, 0, Field::closestCollisionEntry->dist);
        }
        return true;
    }
    if (*out & road) {
        Field::findClosestCollisionEntry(out, road);
        set__Q25Field15DrivableColInfoFPQ26GeoObj11ObjDrivableUsf(info, this, ((frame + mPeriod - offset) & 0x7fff) + 0x8000, Field::closestCollisionEntry->dist);
        return true;
    }
    return false;
}

bool WLwallGC::checkSphereCachedFullPushImpl(const Vector3f& pos, const Vector3f& prev, float radius,
                                              u32 mask, Field::ColInfo* col, u32* out, u32 offset) {
    updateCollisionMatrix(offset);
    updateCollisionScale(offset);
    return mColMgr->checkSphereCachedFullPush(pos, prev, mask, col, out, radius);
}

u32 WLwallGC::getPropertiesBitfield() { return PROPERTY_UPDATE; }

float WLwallGC::getMoveRange() {
    float y, x, z;
    x = mStart.x - mEnd.x;
    y = mStart.y - mEnd.y;
    z = mStart.z - mEnd.z;
    return EGG::Math<float>::sqrt(x*x + y*y + z*z);
}

s32 WLwallGC::vf11c(Field::DrivableColInfo*) { return -1; }
}
