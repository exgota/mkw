#define EGG_VECTOR3F_DESTRUCTOR
#include "geo/course/ObjMiiStatue.hpp"

#include "model/MiiHeadsModel.hpp"
#include "system/MiiManager.hpp"
#include "system/RaceConfig.hpp"

#include <ui/section/SectionMgr.hpp>

extern EGG::Vector3f VEC_INFINITY;

extern "C" {
extern const EGG::Vector3f lbl_802A4100; // zero
extern const EGG::Vector3f RKSystem_ey;
}

/// Rules for picking the Miis
enum MiiPool {
  MII_POOL_MIXED, // mostly Miis that the game makes up, never the same one twice
  MII_POOL_MALE,
  MII_POOL_FEMALE,
  MII_POOL_ALL,
  MII_POOL_COUNT,
};

static s32 sHeadTypes[16] = {0, 0, 0, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2};

/// Scale, x and y of the head
static EGG::Vector3f sHeadPlacements[16] = {
    EGG::Vector3f(0.65f, 0.0f, 2.0f),   EGG::Vector3f(0.65f, 0.0f, 2.0f),  EGG::Vector3f(0.65f, 0.0f, 2.0f),
    EGG::Vector3f(0.85f, 7.0f, 12.0f),  EGG::Vector3f(0.9f, 9.0f, 9.0f),   EGG::Vector3f(0.9f, 9.0f, 11.0f),
    EGG::Vector3f(0.7f, 3.0f, 1.5f),    EGG::Vector3f(0.7f, 1.5f, 8.0f),   EGG::Vector3f(0.75f, -2.0f, 9.0f),
    EGG::Vector3f(0.85f, 7.0f, 12.5f),  EGG::Vector3f(0.7f, 5.0f, 4.0f),   EGG::Vector3f(0.7f, 3.0f, 1.0f),
    EGG::Vector3f(0.9f, 0.0f, 6.0f),    EGG::Vector3f(0.85f, 7.0f, 11.0f), EGG::Vector3f(0.75f, 5.5f, 4.0f),
    EGG::Vector3f(0.75f, 3.0f, 3.0f),
};

static EGG::Vector3f sRideOffset = lbl_802A4100;

static System::MiiRandomParam** sMiiPools;

inline EGG::Vector3f::~Vector3f() {}

inline void ObjMiiStatue::pickMii(s32 kind) {
  System::MiiManager* manager = System::MiiManager::spInstance;
  switch (kind) {
  case 0:
  case 1:
  case 2:
    if (!sMiiPools[MII_POOL_MIXED]) {
      sMiiPools[MII_POOL_MIXED] = new System::MiiRandomParam();
      sMiiPools[MII_POOL_MIXED]->init(30, true, false, false, false, RFLSex_All, true);
    }
    mMii = manager->createRandom(sMiiPools[MII_POOL_MIXED], nullptr, nullptr);
    break;
  case 3:
  case 4:
  case 5:
  case 9:
  case 12:
  case 13:
  case 14:
    if (!sMiiPools[MII_POOL_MALE]) {
      sMiiPools[MII_POOL_MALE] = new System::MiiRandomParam();
      sMiiPools[MII_POOL_MALE]->init(100, false, true, true, true, RFLSex_Male, true);
    }
    mMii = manager->createRandom(sMiiPools[MII_POOL_MALE], nullptr, nullptr);
    break;
  case 6:
  case 10:
  case 11:
  case 15:
    if (!sMiiPools[MII_POOL_FEMALE]) {
      sMiiPools[MII_POOL_FEMALE] = new System::MiiRandomParam();
      sMiiPools[MII_POOL_FEMALE]->init(100, false, true, true, true, RFLSex_Female, true);
    }
    mMii = manager->createRandom(sMiiPools[MII_POOL_FEMALE], nullptr, nullptr);
    break;
  case 7:
  case 8:
    if (!sMiiPools[MII_POOL_ALL]) {
      sMiiPools[MII_POOL_ALL] = new System::MiiRandomParam();
      sMiiPools[MII_POOL_ALL]->init(100, false, true, true, true, RFLSex_All, true);
    }
    mMii = manager->createRandom(sMiiPools[MII_POOL_ALL], nullptr, nullptr);
    break;
  }
}

ObjMiiStatue::ObjMiiStatue(const System::MapdataGeoObj& gobj) : ObjectCollidable(gobj), mGroundTypes(0) {
  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode ==
      System::RaceConfig::Settings::GAMEMODE_CREDITS) {
    mMii = (System::Mii*)UI::SectionMgr::sInstance->mSectionParams->mPlayerMiis.getMii(0);
  } else {
    if (!sMiiPools) {
      sMiiPools = new System::MiiRandomParam*[MII_POOL_COUNT];
    }
    for (s32 i = 0; i < KIND_COUNT; i++) {
      if (sObjectIds[i] == getId()) {
        pickMii(i);
      }
    }
  }

  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId == System::BLOCK_PLAZA) {
    mGround.createDrivableColInfo();
    mRide = mGround.drivableColInfo;
  }
}

const s32 ObjMiiStatue::sObjectIds[KIND_COUNT] = {
    0x14d, 0x14e, 0x14f, // MiiObj01 to 03
    0x166, // MiiStatueM1
    0x2df, // MiiStatueM2
    0x17c, 0x17d, 0x17e, 0x17f,
    0x186, // MiiStatueL2
    0x187, // MiiStatueD2
    0x188, // MiiStatueP1
    0x18d,
    0x2e1, // MiiStatueL3
    0x2e3, // MiiStatueBL1
    0x2e4, // MiiStatueBD1
};

ObjMiiStatue::~ObjMiiStatue() {
  for (s32 i = 0; i < MII_POOL_COUNT; i++) {
    if (sMiiPools && sMiiPools[i]) {
      delete sMiiPools[i];
      sMiiPools[i] = nullptr;
    }
  }
  if (sMiiPools) {
    delete[] sMiiPools;
    sMiiPools = nullptr;
  }
}

void ObjMiiStatue::onStart() {
  for (s32 i = 0; i < KIND_COUNT; i++) {
    if (sObjectIds[i] == getId() && mMii) {
      mHead = new MiiHeadsModel(2, mModel, 0, mMii, sHeadTypes[i]);
      mHead->setPositionAndScale(sHeadPlacements[i].y, sHeadPlacements[i].z, sHeadPlacements[i].x);
    }
  }
  mStartPosition = mPosition;

  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId == System::BLOCK_PLAZA) {
    mRide->init();
    while (true) {
      if (mPosition.y < 0.0f) {
        break;
      }
      if (Field::CourseModel::spInstance->checkSphereFullPush(mPosition, VEC_INFINITY, 0x6cebdfff, &mGround,
                                                              &mGroundTypes, 100.0f, 0)) {
        setPositionY(mPosition.y + mGround.tangentOff.y - 100.0f);
        switch ((s32)mRide->areItemsAllowed()) {
        case false:
          mRide->setDistanceCalcBit();
          break;
        case true:
          mRide->calcDistance(mPosition);
          break;
        }
        break;
      }
      setPosition(VEC3_sub(mPosition, Vec3_scale(RKSystem_ey, 50.0f)));
    }
  }
}

void ObjMiiStatue::update() {
  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId != System::BLOCK_PLAZA) {
    return;
  }
  if (mPosition.y < -25.5f) {
    setVisible(false);
    getClipInfo()->hide();
    return;
  }

  u32 flags = mRide->flags;
  if (flags & Field::DrivableColInfo::FLAG_HAS_DRIVABLE) {
    if (flags & Field::DrivableColInfo::FLAG_CARRY) {
      mRide->updatePosition(mRidePosition);
    }
    if (mRide->flags & Field::DrivableColInfo::FLAG_CARRY_AND_TURN) {
      mRide->updatePositionAndDirection(mRidePosition, mRideDirection);
    }
    if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId == System::BLOCK_PLAZA) {
      mRidePosition.x = mStartPosition.x;
      mRidePosition.z = mStartPosition.z;
    }
    setPosition(Vec3_add(mRidePosition, sRideOffset));
  }
}
