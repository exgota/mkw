// The ghost blocks of SNES Ghost Valley 2. One object owns, draws and tests all of them.
// Several names adapted from Kinoko (MIT): ObjectObakeBlock and ObjectObakeManager
#pragma legacy_struct_alignment off
#define EGG_VECTOR3F_DESTRUCTOR

#include <egg/math/eggMath.hpp>
#include <rvl/gx/gx.h>
#include <rvl/gx/gxAttr.h>
#include <rvl/gx/gxBump.h>
#include <rvl/gx/gxGeometry.h>
#include <rvl/gx/gxPixel.h>
#include <rvl/gx/gxTev.h>
#include <rvl/gx/gxTransform.h>
#include <macros.h>
#include <rvl/mtx/mtx.h>

#include "field/CollisionEntries.hpp"
#include "geo/Object.hpp"
#include "field/KCollision.hpp"
#include "field/ObjectCollisionBox.hpp"
#include "field/ObjectCollisionSphere.hpp"
#include "geo/ObjDrivable.hpp"
#include "geo/ObjectCollidable.hpp"
#include "model/MaterialAccess.hpp"
#include "sound/ObjectActor.hpp"
#include "system/RaceConfig.hpp"
#include "system/RaceManager.hpp"

/// A color as the graphics library takes it: one word
struct ColorWord {
  u8 r, g, b, a;
} ALIGN(4);

struct GXLightObj {
  u32 _00[0x10];
};

extern "C" {
extern const EGG::Vector3f lbl_802A4100; // zero
void makeT__Q23EGG9Matrix34fFRCQ23EGG8Vector3f(EGG::Matrix34f* mtx, const EGG::Vector3f& translation);
void GXBeginDisplayList(void* list, u32 size);
u32 GXEndDisplayList();
void GXCallDisplayList(const void* list, u32 size);
void GXInitLightColor(GXLightObj* light, ColorWord color);
void GXInitLightPos(GXLightObj* light, f32 x, f32 y, f32 z);
void GXLoadLightObjImm(GXLightObj* light, u32 id);
void GXSetChanCtrl(int channel, int enable, int ambientSource, int materialSource, int lightMask, int diffuse, int attenuation);
void GXSetNumChans(int count);
void GXSetChanMatColor(int channel, ColorWord color);
void GXSetChanAmbColor(int channel, ColorWord color);
void GXLoadNrmMtxImm(const f32 mtx[3][4], u32 id);
void GXSetCullMode(int mode);
}

struct ScreenCamera {
  virtual const EGG::Matrix34f& getViewMatrix();
};
struct Screen {
  u8 _00[0x6c];
  ScreenCamera* mCamera; // 0x6c
};
struct ScreenManager {
  u8 _00[0x10];
  Screen* mScreen; // 0x10
};
extern "C" ScreenManager* lbl_1_bss_4168[2];

static inline ScreenManager* getScreenManager(s32 index) { return lbl_1_bss_4168[index]; }

namespace Field {

// Every original file that includes the header of this function starts its constants with 0. The link drops this copy.
__declspec(weak) EGG::Vector3f getColumn(const EGG::Matrix34f& mtx, int column) {
  0.0f;
  f32 x = mtx.mtx[0][column];
  f32 y = mtx.mtx[1][column];
  f32 z = mtx.mtx[2][column];
  return EGG::Vector3f(x, y, z);
}

} // namespace Field

static EGG::Vector3f sUp(0.0f, 1.0f, 0.0f);
static u8 sDisplayList[0x100] ALIGN(32);

inline EGG::Vector3f::~Vector3f() {}

static inline u32 typeBit(Field::KColType type) { return 1 << type; }

class ObakeBlock;

// What the four kinds of checks do with a hit
struct PartialInfo {
  static void update(Field::ColInfoPartial* colInfo, f32 depth, const EGG::Vector3f& offset, const EGG::Vector3f& normal, Field::KColType type) {
    nw4r::math::VEC3Minimize(&colInfo->bboxLow, &colInfo->bboxLow, &offset);
    nw4r::math::VEC3Maximize(&colInfo->bboxHigh, &colInfo->bboxHigh, &offset);
  }
  enum { HAS_FULL_INFO = false };
};
struct FullInfo {
  static void update(Field::ColInfoPartial* colInfo, f32 depth, const EGG::Vector3f& offset, const EGG::Vector3f& normal, Field::KColType type) {
    static_cast<Field::ColInfo*>(colInfo)->update(depth, offset, normal, typeBit(type));
  }
  enum { HAS_FULL_INFO = true };
};
struct MaskOutput {
  static void addType(f32 depth, u32* typeMaskOut, u32 bit, u16 type) { *typeMaskOut |= bit; }
  static void setVariant(u32* typeMaskOut, u32 variant) {}
};
struct EntryOutput {
  static void addType(f32 depth, u32* typeMaskOut, u32 bit, u16 type) { Field::pushCollisionEntry(depth, typeMaskOut, bit, type); }
  static void setVariant(u32* typeMaskOut, u32 variant) { Field::setCurrentColVariant(typeMaskOut, variant); }
};
struct PartialCheck : PartialInfo, MaskOutput {};
struct PartialPushCheck : PartialInfo, EntryOutput {};
struct FullCheck : FullInfo, MaskOutput {};
struct FullPushCheck : FullInfo, EntryOutput {};

class ObjObakeblock : public GeoObj::ObjDrivable {
public:
  enum { GRID_WIDTH = 122, GRID_DEPTH = 116, MAX_BLOCKS = 656 };

  static const f32 cHalfCellSize;
  static const f32 cCellSize;
  static const f32 cGridMinX;
  static const f32 cGridMinZ;

  explicit ObjObakeblock(const System::MapdataGeoObj& gobj);
  virtual ~ObjObakeblock() {}

  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE | PROPERTY_DEBUG_DRAW; }
  virtual void loadCollision() {}
  virtual void updateCollision() {}
  virtual void updateCurrentCollisionScale() {}
  virtual f32 getCollisionDiameter() const { return 100000.0f; }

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
  virtual void drawDebug();
  virtual void update();

  void addBlock(const System::MapdataGeoObj& gobj);

private:
  template <class Check>
  bool check(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start);
  template <class Check>
  bool checkBlocks(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start);

  void sendVertex(u8 position, u8 normal, u8 texCoord);

  static s32 getCellX(f32 x) { return (cHalfCellSize + (x - cGridMinX)) / cCellSize; }
  static s32 getCellZ(f32 z) { return (cHalfCellSize + (z - cGridMinZ)) / cCellSize; }
  void insertBlock(ObakeBlock* block);
  void startFalling(ObakeBlock* block);

  Field::ObjectCollisionBox* mBox;           // 0xac
  Field::ObjectCollisionSphere* mSphere;     // 0xb0
  ObakeBlock* mGrid[GRID_DEPTH][GRID_WIDTH]; // 0xb4
  s32 mBlockCount;                           // 0xddd4
  ObakeBlock* mBlocks[MAX_BLOCKS];           // 0xddd8
  s32 mFallingBlockCount;                    // 0xe818
  ObakeBlock* mFallingBlocks[MAX_BLOCKS];    // 0xe81c
  u32 mDisplayListSize;                      // 0xf25c
  nw4r::g3d::ResMat mMaterial;               // 0xf260
};

/// One block. It stands still until its time has come or somebody touches it, then it falls.
class ObakeBlock : public Object {
public:
  enum State { STATE_RESTING, STATE_FALLING, STATE_GONE };
  static const f32 cFallSpeed;
  static const f32 cFallAcceleration;
  static const f32 cRotationSpeed;

  enum Direction { DIRECTION_180, DIRECTION_90, DIRECTION_270, DIRECTION_0 };

  explicit ObakeBlock(const System::MapdataGeoObj& gobj);

  virtual void init() {}
  virtual void loadCollision() {}
  virtual void updateModel() {}
  virtual void updateCollision() {}
  virtual u32 getDrawPriority() const { return 12; }

  virtual void update();

  Audio::ObjectActor mActor;       // 0xac
  EGG::Vector3f mInitialPosition;  // 0x164
  s32 mState;                      // 0x170
  s32 mDirection;                  // 0x174
  s32 mTime;                       // 0x178, since the start of the fall
  EGG::Vector3f mVelocity;         // 0x17c
  EGG::Vector3f mAngularVelocity;  // 0x188
  EGG::Vector3f mCorners[2];       // 0x194
  s32 _1ac;
  s32 mFallFrame;                  // 0x1b0, 0 if it only falls when touched
};

const f32 ObjObakeblock::cHalfCellSize = 162.5f;
const f32 ObjObakeblock::cCellSize = 325.0f;
const f32 ObjObakeblock::cGridMinX = -30647.498f;
const f32 ObjObakeblock::cGridMinZ = -21092.5f;
const f32 ObakeBlock::cFallSpeed = 2.0f;
const f32 ObakeBlock::cFallAcceleration = 0.5f;
const f32 ObakeBlock::cRotationSpeed = 0.02f;

static const f32 sPositions[8][3] = {
    {-162.5f, 162.5f, -162.5f}, {-162.5f, 162.5f, 162.5f}, {-162.5f, -162.5f, 162.5f}, {-162.5f, -162.5f, -162.5f},
    {162.5f, 162.5f, -162.5f},  {162.5f, -162.5f, -162.5f}, {162.5f, -162.5f, 162.5f}, {162.5f, 162.5f, 162.5f},
};
static const f32 sNormals[8][3] = {
    {-1.0f, 0.0f, 0.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, -1.0f, 0.0f}, {0.0f, 1.0f, 0.0f},
    {0.0f, 0.0f, -1.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f, 0.0f},  {0.0f, 0.0f, 0.0f},
};
static const f32 sTexCoords[9][2] = {
    {0.0f, 0.0f}, {0.5f, 0.0f}, {1.0f, 0.0f}, {0.0f, 0.5f}, {0.5f, 0.5f}, {1.0f, 0.5f}, {0.0f, 1.0f}, {0.5f, 1.0f}, {1.0f, 1.0f},
};

inline void ObjObakeblock::insertBlock(ObakeBlock* block) {
  mBlocks[mBlockCount++] = block;
  s32 x = getCellX(block->mPosition.x);
  s32 z = getCellZ(block->mPosition.z);
  mGrid[z][x] = block;
}

inline void ObjObakeblock::startFalling(ObakeBlock* block) {
  if (block->mState == ObakeBlock::STATE_RESTING) {
    block->mState = ObakeBlock::STATE_FALLING;
    block->update();
    mFallingBlocks[mFallingBlockCount++] = block;
    block->mActor.startSoundLimited(0x33e, 0.0f);
  }
}

ObakeBlock::ObakeBlock(const System::MapdataGeoObj& gobj)
    : Object(gobj), mTime(0), mVelocity(EGG::Vector3f(0.0f, 0.0f, 0.0f)), mAngularVelocity(EGG::Vector3f(0.0f, 0.0f, 0.0f)),
      mFallFrame(gobj.getSetting(2) + gobj.getSetting(1) * 60) {
  EGG::Vector3f rotation = gobj.getRotation();
  f32 z = gobj.getData()->translation.z;
  f32 y = gobj.getData()->translation.y;
  f32 x = gobj.getData()->translation.x;
  mInitialPosition.set(x, y, z);
  if (rotation.y == 0.0f) {
    mDirection = DIRECTION_0;
    mVelocity.z = -1.0f;
    mAngularVelocity.x = -cRotationSpeed;
    mCorners[0] = Vec3_add(mPosition, EGG::Vector3f(162.5f, 162.5f, 162.5f));
    mCorners[1] = Vec3_add(mPosition, EGG::Vector3f(-162.5f, 162.5f, 162.5f));
  } else if (rotation.y == 90.0f) {
    mDirection = DIRECTION_90;
    mVelocity.x = -1.0f;
    mAngularVelocity.z = cRotationSpeed;
    mCorners[0] = Vec3_add(mPosition, EGG::Vector3f(162.5f, 162.5f, 162.5f));
    mCorners[1] = Vec3_add(mPosition, EGG::Vector3f(162.5f, 162.5f, -162.5f));
  } else if (rotation.y == 180.0f) {
    mDirection = DIRECTION_180;
    mVelocity.z = 1.0f;
    mAngularVelocity.x = cRotationSpeed;
    mCorners[0] = Vec3_add(mPosition, EGG::Vector3f(162.5f, 162.5f, -162.5f));
    mCorners[1] = Vec3_add(mPosition, EGG::Vector3f(-162.5f, 162.5f, -162.5f));
  } else if (rotation.y == -90.0f) {
    mDirection = DIRECTION_270;
    mVelocity.x = 1.0f;
    mAngularVelocity.z = -cRotationSpeed;
    mCorners[0] = Vec3_add(mPosition, EGG::Vector3f(-162.5f, 162.5f, 162.5f));
    mCorners[1] = Vec3_add(mPosition, EGG::Vector3f(-162.5f, 162.5f, -162.5f));
  }
  mActor.link(this, 0);
}

ObjObakeblock::ObjObakeblock(const System::MapdataGeoObj& gobj) : ObjDrivable(gobj), mBlockCount(0) {
  mBox = new Field::ObjectCollisionBox(195.00002f, 130.0f, 195.00002f, EGG::Vector3f(0.0f, 0.0f, 0.0f));
  mSphere = new Field::ObjectCollisionSphere(1.0f, EGG::Vector3f(0.0f, 0.0f, 0.0f));
  addBlock(gobj);
}

void ObjObakeblock::addBlock(const System::MapdataGeoObj& gobj) { insertBlock(new ObakeBlock(gobj)); }

void ObjObakeblock::onStart() {
  GXBeginDisplayList(sDisplayList, sizeof(sDisplayList));
  GXBegin(0x90, 0, 36);
  sendVertex(0, 0, 4);
  sendVertex(1, 0, 5);
  sendVertex(2, 0, 8);
  sendVertex(2, 0, 8);
  sendVertex(3, 0, 7);
  sendVertex(0, 0, 4);
  sendVertex(4, 1, 4);
  sendVertex(5, 1, 7);
  sendVertex(6, 1, 6);
  sendVertex(6, 1, 6);
  sendVertex(7, 1, 3);
  sendVertex(4, 1, 4);
  sendVertex(2, 2, 3);
  sendVertex(6, 2, 0);
  sendVertex(5, 2, 1);
  sendVertex(5, 2, 1);
  sendVertex(3, 2, 4);
  sendVertex(2, 2, 3);
  sendVertex(1, 3, 1);
  sendVertex(0, 3, 4);
  sendVertex(4, 3, 5);
  sendVertex(4, 3, 5);
  sendVertex(7, 3, 2);
  sendVertex(1, 3, 1);
  sendVertex(5, 4, 3);
  sendVertex(4, 4, 0);
  sendVertex(0, 4, 1);
  sendVertex(0, 4, 1);
  sendVertex(3, 4, 4);
  sendVertex(5, 4, 3);
  sendVertex(6, 5, 4);
  sendVertex(2, 5, 3);
  sendVertex(1, 5, 0);
  sendVertex(1, 5, 0);
  sendVertex(7, 5, 1);
  sendVertex(6, 5, 4);
  mDisplayListSize = ROUND_UP(GXEndDisplayList(), 32);
  setVisible(false);
}

void ObjObakeblock::sendVertex(u8 position, u8 normal, u8 texCoord) {
  WGPIPE.c = position;
  WGPIPE.c = normal;
  WGPIPE.c = texCoord;
}

#pragma push
#pragma legacy_struct_alignment on

static const GXColor cLightColor = {180, 180, 180, 255};

static inline ColorWord toWord(const GXColor& color) {
  u32 word = *reinterpret_cast<const u32*>(&color);
  return *reinterpret_cast<ColorWord*>(&word);
}

static inline ColorWord getMaterialColor() {
  GXColor color = {0, 0, 0, 255};
  return toWord(color);
}

static inline ColorWord getAmbientColor() {
  GXColor color = {0, 0, 0, 255};
  return toWord(color);
}

/// Black that lets the background through
struct FadeColor : GXColor {
  explicit FadeColor(u8 alpha) {
    *reinterpret_cast<u32*>(this) = 0;
    a = alpha;
  }
};

static inline void transform(const EGG::Matrix34f& mtx, const EGG::Vector3f& from, EGG::Vector3f& to) {
  PSMTXMultVec(mtx.mtx, (const Vec*)&from, (Vec*)&to);
}

static inline void setTranslation(EGG::Matrix34f& mtx, const EGG::Vector3f& translation) {
  mtx.mtx[0][3] = translation.x;
  mtx.mtx[1][3] = translation.y;
  mtx.mtx[2][3] = translation.z;
}

void ObjObakeblock::drawDebug() {
  GXClearVtxDesc();
  GXSetVtxAttrFmt(0, GX_ATTR_VTX_POS, 1, 4, 0);
  GXSetVtxDesc(GX_ATTR_VTX_POS, 2);
  GXSetArray(GX_ATTR_VTX_POS, sPositions, sizeof(sPositions[0]));
  GXSetVtxAttrFmt(0, GX_ATTR_VTX_NRM, 0, 4, 0);
  GXSetVtxDesc(GX_ATTR_VTX_NRM, 2);
  GXSetArray(GX_ATTR_VTX_NRM, sNormals, sizeof(sNormals[0]));
  GXSetVtxAttrFmt(0, GX_ATTR_VTX_TEX_COORD, 1, 4, 0);
  GXSetVtxDesc(GX_ATTR_VTX_TEX_COORD, 2);
  GXSetArray(GX_ATTR_VTX_TEX_COORD, sTexCoords, sizeof(sTexCoords[0]));

  EGG::Matrix34f viewMtx = getScreenManager(0)->mScreen->mCamera->getViewMatrix();
  GXLightObj light;
  EGG::Vector3f lightPosition = viewMtx.multVector(EGG::Vector3f(0.0f, 5000.0f, 0.0f));
  GXColor lightColor = cLightColor;
  GXInitLightColor(&light, toWord(lightColor));
  GXInitLightPos(&light, lightPosition.x, lightPosition.y, lightPosition.z);
  GXLoadLightObjImm(&light, 1);

  mMaterial = nw4r::g3d::ResMdl(mModel->mResMdl).GetResMat("a_obakeblock");
  GXLoadTexObj(mMaterial.GetResTexObj().GetTexObj((GXTexMapID)0), 0);
  GXSetChanCtrl(4, 1, 0, 0, 1, 2, 2);
  GXSetNumTexGens(1);
  GXSetNumChans(1);
  GXSetNumTevStages(1);
  GXSetNumIndStages(0);
  GXSetTevSwapMode(0, 0, 0);
  GXSetTevOrder(0, 0, 0, 4);
  GXSetTevOp((GXTevStageID)0, 1);
  GXSetBlendMode(1, 4, 5, 0);

  EGG::Matrix34f blockMtx;
  blockMtx.makeIdentity();
  EGG::Matrix34f modelViewMtx;
  PSMTXConcat(viewMtx.mtx, blockMtx.mtx, modelViewMtx.mtx);
  EGG::Vector3f position;
  PSMTXMultVec(viewMtx.mtx, (const Vec*)&mBlocks[0]->mPosition, (Vec*)&position);
  modelViewMtx.mtx[0][3] = position.x;
  modelViewMtx.mtx[1][3] = position.y;
  modelViewMtx.mtx[2][3] = position.z;
  EGG::Matrix34f normalMtx;
  PSMTXInvXpose(modelViewMtx.mtx, normalMtx.mtx);
  GXLoadNrmMtxImm(normalMtx.mtx, 0);
  GXSetChanMatColor(4, getMaterialColor());
  GXSetChanAmbColor(4, getAmbientColor());
  GXSetDstAlpha(1, 0);
  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mModeFlags & System::RaceConfig::Settings::MODE_FLAG_MIRROR) {
    GXSetCullMode(1);
  } else {
    GXSetCullMode(2);
  }

  for (s32 i = 0; i < mBlockCount; i++) {
    if (mBlocks[i]->mState == ObakeBlock::STATE_RESTING) {
      EGG::Matrix34f& mtx = modelViewMtx;
      transform(viewMtx, mBlocks[i]->mPosition, position);
      setTranslation(mtx, position);
      GXLoadPosMtxImm(mtx.mtx, 0);
      GXCallDisplayList(sDisplayList, mDisplayListSize);
    }
  }
  for (s32 i = 0; i < mFallingBlockCount; i++) {
    if (mFallingBlocks[i]->mState == ObakeBlock::STATE_FALLING) {
      s32 time = mFallingBlocks[i]->mTime;
      GXSetChanMatColor(4, toWord(FadeColor(time > 255 ? 0 : static_cast<u8>(255 - time))));
      blockMtx.makeRT(mFallingBlocks[i]->getRotation(), mFallingBlocks[i]->mPosition);
      PSMTXConcat(viewMtx.mtx, blockMtx.mtx, modelViewMtx.mtx);
      GXLoadPosMtxImm(modelViewMtx.mtx, 0);
      PSMTXInvXpose(modelViewMtx.mtx, normalMtx.mtx);
      GXLoadNrmMtxImm(normalMtx.mtx, 0);
      GXCallDisplayList(sDisplayList, mDisplayListSize);
    }
  }
}

#pragma pop

void ObjObakeblock::update() {
  if (MapObjManager::spInstance->mIsTimeTrial || MapObjManager::spInstance->mIsOnline) {
    s32 frame = System::RaceManager::spInstance->timer;
    for (s32 i = 0; i < mBlockCount; i++) {
      if (mBlocks[i]->mFallFrame > 0 && mBlocks[i]->mFallFrame <= frame) {
        startFalling(mBlocks[i]);
      }
    }
  }
  for (s32 i = 0; i < mFallingBlockCount; i++) {
    mFallingBlocks[i]->update();
  }
}

void ObakeBlock::update() {
  if (mState == STATE_FALLING) {
    setPosition(Vec3_add(mInitialPosition, Vec3_scale(mVelocity, cFallSpeed * mTime)));
    setRotation(Vec3_scale(mAngularVelocity, mTime));
    setPositionY(mInitialPosition.y - (cFallAcceleration * mTime) * (cFallAcceleration * mTime));
    if (mTime++ > 255) {
      mState = STATE_GONE;
    }
  }
}

template <class Check>
bool ObjObakeblock::check(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start) {
  return checkBlocks<Check>(pos, prevPos, radius, typeMask, colInfo, typeMaskOut, start);
}

/// Tests the block below the position and its eight neighbours, the sides and the top of each one separately.
template <class Check>
bool ObjObakeblock::checkBlocks(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start) {
  bool ret = false;
  s32 x = getCellX(pos.x);
  s32 z = getCellZ(pos.z);
  EGG::Matrix34f mtx;
  makeT__Q23EGG9Matrix34fFRCQ23EGG8Vector3f(&mtx, pos);
  mSphere->transform(mtx, EGG::Vector3f(radius, radius, radius), lbl_802A4100);

  EGG::Vector3f distance;
  for (s32 i = z - 1; i <= z + 1; i++) {
    for (s32 j = x - 1; j <= x + 1; j++) {
      if (0 > j || GRID_WIDTH <= j || 0 > i || GRID_DEPTH <= i) {
        continue;
      }
      ObakeBlock* block = mGrid[i][j];
      if (!block) {
        continue;
      }

      Field::KColType roadType = Field::COL_TYPE_ROAD;
      Field::KColType wallType = Field::COL_TYPE_SPECIAL_WALL;
      if (typeMask & (1 << wallType)) {
        makeT__Q23EGG9Matrix34fFRCQ23EGG8Vector3f(&mtx, block->mPosition);
        mBox->setBoundingRadius(85.0f);
        mBox->transform(mtx, EGG::Vector3f(1.0f, 1.1f, 1.0f), lbl_802A4100);
        bool hit = mSphere->check(*mBox, distance);
        if (hit) {
          f32 depth = EGG::Math<f32>::sqrt(distance.squaredLength());
          EGG::Vector3f normal = distance;
          normal.normalise();
          if (0.0f <= normal.y && normal.y <= 0.9f) {
            if (colInfo) {
              Check::update(colInfo, depth, distance, normal, Field::COL_TYPE_SPECIAL_WALL);
            }
            if (typeMaskOut) {
              Check::addType(depth, typeMaskOut, 1 << wallType, wallType);
              Check::setVariant(typeMaskOut, 2);
            }
            if (!MapObjManager::spInstance->mIsTimeTrial && !MapObjManager::spInstance->mIsOnline &&
                (typeMask & KCL_TYPE_BIT(Field::COL_TYPE_ITEM_STATE_MODIFIER))) {
              startFalling(block);
            }
          } else {
            hit = false;
          }
        }
        ret = ret || hit;
      }

      if (typeMask & (1 << roadType)) {
        makeT__Q23EGG9Matrix34fFRCQ23EGG8Vector3f(&mtx, block->mPosition);
        mBox->transform(mtx, EGG::Vector3f(1.0f, 0.95f, 1.0f), lbl_802A4100);
        bool hit = mSphere->check(*mBox, distance);
        if (hit) {
          f32 depth = EGG::Math<f32>::sqrt(distance.squaredLength());
          EGG::Vector3f normal = distance;
          normal.normalise();
          if (0.9f < normal.y) {
            if (!MapObjManager::spInstance->mIsTimeTrial && !MapObjManager::spInstance->mIsOnline &&
                (typeMask & KCL_TYPE_BIT(Field::COL_TYPE_ITEM_STATE_MODIFIER))) {
              startFalling(block);
              hit = false;
            } else {
              if (colInfo) {
                Check::update(colInfo, depth, distance, normal, Field::COL_TYPE_ROAD);
              }
              if (Check::HAS_FULL_INFO && colInfo && static_cast<Field::ColInfo*>(colInfo)->drivableColInfo && typeMaskOut) {
                Check::addType(depth, typeMaskOut, KCL_TYPE_BIT(Field::COL_TYPE_SOLID_OOB), Field::COL_TYPE_SOLID_OOB);
              } else if (typeMaskOut) {
                Check::addType(depth, typeMaskOut, 1 << roadType, roadType);
              }
            }
          } else {
            hit = false;
          }
        }
        ret = ret || hit;
      }
    }
  }
  return ret;
}
