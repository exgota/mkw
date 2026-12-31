#include "CourseModel.hpp"

#include <rvl/gx/gx.h>
#include <system/RaceConfig.hpp>

#include <nw4r/ut/utColor.hpp>

extern "C" EGG::Vector3f VEC_INFINITY; // TODO: CourseColManager .bss
extern "C" Field::ColInfo* gColInfo; // TODO: CourseColManager .data 0x808a6714

#include "CollisionEntries.hpp"
#include "camera/CameraManager.hpp"
#include "model/MaterialAccess.hpp"
#include "model/MaterialModelDirector.hpp"
#include "model/ModelDirector.hpp"

namespace {
struct ThisFile;
}

using namespace System;

//! The course model of Moonview Highway, which is darker on the screens that look at a tunnel.
class MoonDrawModel : public MaterialModelDirector {
public:
  MoonDrawModel(u32 drawPriority);
  void onDraw(u32 screenIdx) override;

  s32 mState[4]; // 0x74, for each screen
};
static_assert(sizeof(MoonDrawModel) == 0x84);

extern const char* sMoonMaterialNames[12];

inline s32 getMoonMaterialCount() { return 12; }

// .bss (initialized in __sinit to 12)
s32 sMoonMaterialCount = getMoonMaterialCount();

MoonDrawModel::MoonDrawModel(u32 drawPriority) : MaterialModelDirector(drawPriority, 0) {
  #pragma warn_no_side_effect off
  0.0f;
  #pragma warn_no_side_effect on
  mState[0] = 2;
  mState[1] = 2;
  mState[2] = 2;
  mState[3] = 2;
}

//! A color that is copied as one word
struct AlignedColor {
  u8 r, g, b, a;
} __attribute__((aligned(4)));

inline AlignedColor getRaceColor() {
  static const GXColor color = {0x30, 0x2b, 0x28, 0x00};
  return *(const AlignedColor*)&color;
}

inline AlignedColor getAutoColor() {
  static const GXColor color = {0x00, 0x02, 0x03, 0x00};
  return *(const AlignedColor*)&color;
}

void MoonDrawModel::onDraw(u32 screenIdx) {
  bool isAutoCamera = CameraManager::spInstance->mSortedCameras[screenIdx]->isAutoCamera();
  selectMaterials(screenIdx);
  if (mState[screenIdx] == (isAutoCamera ? 0 : 1)) {
    return;
  }

  AlignedColor color = isAutoCamera ? getAutoColor() : getRaceColor();

  for (u32 i = 0; i < mCount; i++) {
    nw4r::g3d::ResMat mat = getResMdl().GetResMat(sMoonMaterialNames[i]);
    u32 matId = mat.GetID();
    nw4r::g3d::ScnMdl::CopiedMatAccess access(mCurScnMdl->getScnMdl(), matId);
    nw4r::g3d::ResMatTevColor tevColor = access.GetResMatTevColorEx();
    GXSetTevColor__Q34nw4r3g3d14ResMatTevColorF11_GXTevRegID8_GXColor(&tevColor, GX_TEV_REG_ID_1, *(const u32*)&color);
    tevColor.DCStore(false);
  }
  mState[screenIdx] = isAutoCamera ? 0 : 1;
}

const char* sMoonMaterialNames[12] = {
    "Goal_Merg",
    "Iwa",
    "Iwa_alfa",
    "Nuki_Ryoumen",
    "WallMerg00",
    "moon_kabe0000",
    "moon_road00",
    "road",
    "road01",
    "road02",
    "road03",
    "siba00",
};

namespace Field {
CourseModel* CourseModel::spInstance;

inline KCollisionHeader* getKcl(const char* name) {
  return (KCollisionHeader*)ResourceManager::getInstance()->getFile(1, name, nullptr);
}

void CourseModel::createInstance() {
  if (!spInstance) {
    spInstance = new CourseModel();
  }
}

void CourseModel::destroyInstance() {
  delete spInstance;
  spInstance = nullptr;
}

void CourseModel::loadModels(bool isCourse, nw4r::g3d::ResFile& resFile, ModelDirector** drawModel, const char* modelPath, char* modelName, u32 flags) {
  if (isCourse && RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId == MOONVIEW_HIGHWAY) {
    MoonDrawModel* model = new MoonDrawModel(flags);
    model->setMaterials(sMoonMaterialNames, sMoonMaterialCount, true);
    *drawModel = model;
  } else {
    *drawModel = new ModelDirector(flags, 0);
  }

  ModelDirector::bindResFile(resFile, 1, modelPath);
  (*drawModel)->loadWithOption(modelName, resFile, isCourse ? 0x100 : 0, nullptr);

  EGG::Matrix34f mtx;
  mtx.makeS(EGG::Vector3f(1.0f, 1.0f, 1.0f));
  (*drawModel)->setMtx(mtx);
  nw4r::g3d::ResFile animationFile = resFile;
  ModelDirector* model = *drawModel;
  model->linkAllAnimations(animationFile);
}

CourseModel::CourseModel() {
  KCollisionHeader* kclHeader = getKcl("course.kcl");
  CourseColManager::createInstance();
  CourseColManager::spInstance->init(*kclHeader);

  const char* courseBackupName = "course_d_model.brres";
  const char* vrcornBackupName = "vrcorn_d_model.brres";
  const char* courseModelFile =
      ModelDirector::resFileExists(1, courseBackupName) ? courseBackupName : "course_model.brres";
  const char* vrcornModelFile =
      ModelDirector::resFileExists(1, vrcornBackupName) ? vrcornBackupName : "vrcorn_model.brres";

  CourseModel::loadModels(true, this->courseRes, &this->courseModel, courseModelFile, "course", 6);
  CourseModel::loadModels(false, this->vrcornRes, &this->vrcornModel, vrcornModelFile, "vrcorn", 4);

  this->softWallColInfo = nullptr;
}

CourseModel::~CourseModel() {
  CourseColManager::destroyInstance();
  delete this->courseModel;
  delete this->vrcornModel;
}

void CourseModel::setSoftWallColInfo(SoftWallColInfo* softWallColInfo) {
  this->softWallColInfo = softWallColInfo;
}

void CourseModel::narrowScopeLocal(const EGG::Vector3f& pos, f32 radius, u32 typeMask, u32 unused) {
  CourseColManager::spInstance->scaledNarrowScopeLocal(nullptr, pos, typeMask, 1.0f, radius, unused);
  GeoObj::ObjDrivableManager::spInstance->narrowScopeLocal(pos, radius, typeMask, unused);
}

inline void CourseModel::setMoonMaterials(const GXColor& color) {
  for (s32 i = 0; i < sMoonMaterialCount; i++) {
    nw4r::g3d::ResMat mat = courseModel->getResMdl().GetResMat(sMoonMaterialNames[i]);
    if (mat.IsValid()) {
      nw4r::g3d::ResMatTevColor tevColor = mat.GetResMatTevColor();
      GXSetTevColor__Q34nw4r3g3d14ResMatTevColorF11_GXTevRegID8_GXColor(&tevColor, GX_TEV_REG_ID_1, color);
      tevColor.DCStore(false);
    }
  }
}

void CourseModel::resetMoonMaterials() {
  MaterialColor color(0);
  setMoonMaterials(color);
}

void CourseModel::setMoonMaterialsDefault() {
  GXColor color = {0x30, 0x2b, 0x28, 0x00};
  setMoonMaterials(color);
}

void CourseModel::setMoonMaterialsColor(const MaterialColor& color) {
  for (s32 i = 0; i < sMoonMaterialCount; i++) {
    nw4r::g3d::ResMat mat = courseModel->getResMdl().GetResMat(sMoonMaterialNames[i]);
    if (mat.IsValid()) {
      nw4r::g3d::ResMatTevColor tevColor = mat.GetResMatTevColor();
      GXSetTevColor__Q34nw4r3g3d14ResMatTevColorF11_GXTevRegID8_GXColor(&tevColor, GX_TEV_REG_ID_1, color);
      tevColor.DCStore(false);
    }
  }
}

#pragma legacy_struct_alignment off

struct SoftWallColInfoNuller {
  SoftWallColInfo** accessor;

  SoftWallColInfoNuller();

  ~SoftWallColInfoNuller() {
    if (accessor != nullptr) {
      CourseColManager::spInstance->setSoftWallColInfo(nullptr);
      *accessor = nullptr;
    }
  }
};

SoftWallColInfoNuller::SoftWallColInfoNuller() { }

bool CourseModel::checkPointPartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, ColInfoPartial* colInfo, u32* typeMaskOut) {
  SoftWallColInfoNuller nuller;
  nuller.accessor = nullptr;
  if (this->softWallColInfo) {
    nuller.accessor = &this->softWallColInfo;
    CourseColManager::spInstance->setSoftWallColInfo(this->softWallColInfo);
  }

  SoftWallColInfo* swColInfo = this->softWallColInfo;
  if (colInfo != nullptr) {
    colInfo->bboxLow.setZero();
    colInfo->bboxHigh.setZero();
  }
  if (typeMaskOut != nullptr) {
    *typeMaskOut = 0;
  }
  if (swColInfo) {
    swColInfo->bboxLow.setZero();
    swColInfo->bboxHigh.setZero();
    swColInfo->dist = -FLT_MIN;
  }

  bool hasCourseCol = CourseColManager::spInstance->checkPointPartial(nullptr, pos, prevPos, typeMask, colInfo, typeMaskOut, 1.0f);
  bool hasCol = GeoObj::ObjDrivableManager::spInstance->checkPointPartial(pos, prevPos, typeMask, colInfo, typeMaskOut) || hasCourseCol;

  if (hasCol) {
    if (colInfo != nullptr) {
      nw4r::math::VEC3Add(&colInfo->tangentOff, &colInfo->bboxLow, &colInfo->bboxHigh);
    }
    if (swColInfo != nullptr) {
      nw4r::math::VEC3Add(&swColInfo->tangentOff, &swColInfo->bboxLow, &swColInfo->bboxHigh);
    }
  }

  return hasCol;
}

bool CourseModel::checkPointPartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, ColInfoPartial* colInfo, u32* typeMaskOut) {
  SoftWallColInfoNuller nuller;
  nuller.accessor = nullptr;
  if (this->softWallColInfo) {
    nuller.accessor = &this->softWallColInfo;
    CourseColManager::spInstance->setSoftWallColInfo(this->softWallColInfo);
  }

  SoftWallColInfo* swColInfo = this->softWallColInfo;
  if (colInfo != nullptr) {
    colInfo->bboxLow.setZero();
    colInfo->bboxHigh.setZero();
  }
  if (typeMaskOut != nullptr) {
    resetCollisionEntries(typeMaskOut);
  }
  if (swColInfo) {
    swColInfo->bboxLow.setZero();
    swColInfo->bboxHigh.setZero();
    swColInfo->dist = -FLT_MIN;
  }

  bool hasCourseCol = CourseColManager::spInstance->checkPointPartialPush(nullptr, pos, prevPos, typeMask, colInfo, typeMaskOut, 1.0f);
  bool hasCol = GeoObj::ObjDrivableManager::spInstance->checkPointPartialPush(pos, prevPos, typeMask, colInfo, typeMaskOut) || hasCourseCol;

  if (hasCol) {
    if (colInfo != nullptr) {
      nw4r::math::VEC3Add(&colInfo->tangentOff, &colInfo->bboxLow, &colInfo->bboxHigh);
    }
    if (swColInfo != nullptr) {
      nw4r::math::VEC3Add(&swColInfo->tangentOff, &swColInfo->bboxLow, &swColInfo->bboxHigh);
    }
  }

  return hasCol;
}

bool CourseModel::checkPointFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, ColInfo* colInfo, u32* typeMaskOut) {
  SoftWallColInfoNuller nuller;
  nuller.accessor = nullptr;
  if (this->softWallColInfo) {
    nuller.accessor = &this->softWallColInfo;
    CourseColManager::spInstance->setSoftWallColInfo(this->softWallColInfo);
  }

  SoftWallColInfo* swColInfo = this->softWallColInfo;
  if (colInfo != nullptr) {
    colInfo->bboxLow.setZero();
    colInfo->bboxHigh.setZero();
    colInfo->_50 = -FLT_MIN;
    colInfo->wallDist = -FLT_MIN;
    colInfo->floorDist = -FLT_MIN;
    colInfo->colPerpendicularity = 0.0f;
  }
  if (typeMaskOut != nullptr) {
    *typeMaskOut = 0;
  }
  if (swColInfo) {
    swColInfo->bboxLow.setZero();
    swColInfo->bboxHigh.setZero();
    swColInfo->dist = -FLT_MIN;
  }

  if (colInfo != nullptr) {
    DrivableColInfo* dColInfo = colInfo->drivableColInfo;
    if (colInfo->drivableColInfo != nullptr) {
      if ((dColInfo->flags & 0x100) != 0) {
        typeMask &= dColInfo->unk_807bd954();
        if ((dColInfo->flags & 0x80) != 0) {
          u32 itemStateModifierFlags = 0;
          if (CourseColManager::spInstance->checkPointPartial(
              nullptr, pos, VEC_INFINITY, KCL_ATTRIBUTE_TYPE_BIT(COL_TYPE_ITEM_STATE_MODIFIER), gColInfo, &itemStateModifierFlags, 1.0f)) {
            dColInfo->flags |= 0x400;
          }
        }
      } else {
        dColInfo->reset();
      }
    }
  }

  bool hasCourseCol = CourseColManager::spInstance->checkPointFull(nullptr, pos, prevPos, typeMask, colInfo, typeMaskOut, 1.0f);
  bool hasCol = GeoObj::ObjDrivableManager::spInstance->checkPointFull(pos, prevPos, typeMask, colInfo, typeMaskOut) || hasCourseCol;

  if (hasCol) {
    if (colInfo != nullptr) {
      colInfo->calcTangentOff();
    }
    if (swColInfo != nullptr) {
      nw4r::math::VEC3Add(&swColInfo->tangentOff, &swColInfo->bboxLow, &swColInfo->bboxHigh);
    }
  }

  return hasCol;
}

bool CourseModel::checkPointFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, ColInfo* colInfo, u32* typeMaskOut) {
  SoftWallColInfoNuller nuller;
  nuller.accessor = nullptr;
  if (this->softWallColInfo) {
    nuller.accessor = &this->softWallColInfo;
    CourseColManager::spInstance->setSoftWallColInfo(this->softWallColInfo);
  }

  SoftWallColInfo* swColInfo = this->softWallColInfo;
  if (colInfo != nullptr) {
    colInfo->bboxLow.setZero();
    colInfo->bboxHigh.setZero();
    colInfo->_50 = -FLT_MIN;
    colInfo->wallDist = -FLT_MIN;
    colInfo->floorDist = -FLT_MIN;
    colInfo->colPerpendicularity = 0.0f;
  }
  if (typeMaskOut != nullptr) {
    resetCollisionEntries(typeMaskOut);
  }
  if (swColInfo) {
    swColInfo->bboxLow.setZero();
    swColInfo->bboxHigh.setZero();
    swColInfo->dist = -FLT_MIN;
  }

  if (colInfo != nullptr) {
    DrivableColInfo* dColInfo = colInfo->drivableColInfo;
    if (colInfo->drivableColInfo != nullptr) {
      if ((dColInfo->flags & 0x100) != 0) {
        typeMask &= dColInfo->unk_807bd954();
        if ((dColInfo->flags & 0x80) != 0) {
          u32 itemStateModifierFlags = 0;
          if (CourseColManager::spInstance->checkPointPartial(
              nullptr, pos, VEC_INFINITY, KCL_ATTRIBUTE_TYPE_BIT(COL_TYPE_ITEM_STATE_MODIFIER), gColInfo, &itemStateModifierFlags, 1.0f)) {
            dColInfo->flags |= 0x400;
          }
        }
      } else {
        dColInfo->reset();
      }
    }
  }

  bool hasCourseCol = CourseColManager::spInstance->checkPointFullPush(nullptr, pos, prevPos, typeMask, colInfo, typeMaskOut, 1.0f);
  bool hasCol = GeoObj::ObjDrivableManager::spInstance->checkPointFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut) || hasCourseCol;

  if (hasCol) {
    if (colInfo != nullptr) {
      colInfo->calcTangentOff();
    }
    if (swColInfo != nullptr) {
      nw4r::math::VEC3Add(&swColInfo->tangentOff, &swColInfo->bboxLow, &swColInfo->bboxHigh);
    }
  }

  return hasCol;
}

bool CourseModel::checkSpherePartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, ColInfoPartial* colInfo, u32* typeMaskOut, f32 radius, u32 start) {
  SoftWallColInfoNuller nuller;
  nuller.accessor = nullptr;
  if (this->softWallColInfo) {
    nuller.accessor = &this->softWallColInfo;
    CourseColManager::spInstance->setSoftWallColInfo(this->softWallColInfo);
  }

  SoftWallColInfo* swColInfo = this->softWallColInfo;
  if (colInfo != nullptr) {
    colInfo->bboxLow.setZero();
    colInfo->bboxHigh.setZero();
  }
  if (typeMaskOut != nullptr) {
    *typeMaskOut = 0;
  }
  if (swColInfo) {
    swColInfo->bboxLow.setZero();
    swColInfo->bboxHigh.setZero();
    swColInfo->dist = -FLT_MIN;
  }

  bool hasCourseCol = typeMask != 0 && CourseColManager::spInstance->checkSpherePartial(nullptr, pos, prevPos, typeMask, colInfo, typeMaskOut, 1.0f, radius);
  bool hasCol = GeoObj::ObjDrivableManager::spInstance->checkSpherePartial(pos, prevPos, typeMask, colInfo, typeMaskOut, radius, start) || hasCourseCol;

  if (hasCol) {
    if (colInfo != nullptr) {
      nw4r::math::VEC3Add(&colInfo->tangentOff, &colInfo->bboxLow, &colInfo->bboxHigh);
    }
    if (swColInfo != nullptr) {
      nw4r::math::VEC3Add(&swColInfo->tangentOff, &swColInfo->bboxLow, &swColInfo->bboxHigh);
    }
  }

  return hasCol;
}

bool CourseModel::checkSpherePartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, ColInfoPartial* colInfo, u32* typeMaskOut, f32 radius, u32 start) {
  SoftWallColInfoNuller nuller;
  nuller.accessor = nullptr;
  if (this->softWallColInfo) {
    nuller.accessor = &this->softWallColInfo;
    CourseColManager::spInstance->setSoftWallColInfo(this->softWallColInfo);
  }

  SoftWallColInfo* swColInfo = this->softWallColInfo;
  if (colInfo != nullptr) {
    colInfo->bboxLow.setZero();
    colInfo->bboxHigh.setZero();
  }
  if (typeMaskOut != nullptr) {
    resetCollisionEntries(typeMaskOut);
  }
  if (swColInfo) {
    swColInfo->bboxLow.setZero();
    swColInfo->bboxHigh.setZero();
    swColInfo->dist = -FLT_MIN;
  }

  bool hasCourseCol = typeMask != 0 && CourseColManager::spInstance->checkSpherePartialPush(nullptr, pos, prevPos, typeMask, colInfo, typeMaskOut, 1.0f, radius);
  bool hasCol = GeoObj::ObjDrivableManager::spInstance->checkSpherePartialPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius, start) || hasCourseCol;

  if (hasCol) {
    if (colInfo != nullptr) {
      nw4r::math::VEC3Add(&colInfo->tangentOff, &colInfo->bboxLow, &colInfo->bboxHigh);
    }
    if (swColInfo != nullptr) {
      nw4r::math::VEC3Add(&swColInfo->tangentOff, &swColInfo->bboxLow, &swColInfo->bboxHigh);
    }
  }

  return hasCol;
}

bool CourseModel::checkSphereFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, ColInfo* colInfo, u32* typeMaskOut, f32 radius, u32 start) {
  SoftWallColInfoNuller nuller;
  nuller.accessor = nullptr;
  if (this->softWallColInfo) {
    nuller.accessor = &this->softWallColInfo;
    CourseColManager::spInstance->setSoftWallColInfo(this->softWallColInfo);
  }

  SoftWallColInfo* swColInfo = this->softWallColInfo;
  if (colInfo != nullptr) {
    colInfo->bboxLow.setZero();
    colInfo->bboxHigh.setZero();
    colInfo->_50 = -FLT_MIN;
    colInfo->wallDist = -FLT_MIN;
    colInfo->floorDist = -FLT_MIN;
    colInfo->colPerpendicularity = 0.0f;
  }
  if (typeMaskOut != nullptr) {
    *typeMaskOut = 0;
  }
  if (swColInfo) {
    swColInfo->bboxLow.setZero();
    swColInfo->bboxHigh.setZero();
    swColInfo->dist = -FLT_MIN;
  }

  if (colInfo != nullptr) {
    DrivableColInfo* dColInfo = colInfo->drivableColInfo;
    if (colInfo->drivableColInfo != nullptr) {
      if ((dColInfo->flags & 0x100) != 0) {
        typeMask &= dColInfo->unk_807bd954();
        if ((dColInfo->flags & 0x80) != 0) {
          u32 itemStateModifierFlags = 0;
          if (CourseColManager::spInstance->checkPointPartial(
              nullptr, pos, VEC_INFINITY, KCL_ATTRIBUTE_TYPE_BIT(COL_TYPE_ITEM_STATE_MODIFIER), gColInfo, &itemStateModifierFlags, 1.0f)) {
            dColInfo->flags |= 0x400;
          }
        }
      } else {
        dColInfo->reset();
      }
    }
  }

  bool hasCourseCol = typeMask != 0 && CourseColManager::spInstance->checkSphereFull(nullptr, pos, prevPos, typeMask, colInfo, typeMaskOut, 1.0f, radius);
  bool hasCol = GeoObj::ObjDrivableManager::spInstance->checkSphereFull(pos, prevPos, typeMask, colInfo, typeMaskOut, radius, start) || hasCourseCol;

  if (hasCol) {
    if (colInfo != nullptr) {
      colInfo->calcTangentOff();
    }
    if (swColInfo != nullptr) {
      nw4r::math::VEC3Add(&swColInfo->tangentOff, &swColInfo->bboxLow, &swColInfo->bboxHigh);
    }
  }

  return hasCol;
}

bool CourseModel::checkSphereFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, ColInfo* colInfo, u32* typeMaskOut, f32 radius, u32 start) {
  SoftWallColInfoNuller nuller;
  nuller.accessor = nullptr;
  if (this->softWallColInfo) {
    nuller.accessor = &this->softWallColInfo;
    CourseColManager::spInstance->setSoftWallColInfo(this->softWallColInfo);
  }

  SoftWallColInfo* swColInfo = this->softWallColInfo;
  if (colInfo != nullptr) {
    colInfo->bboxLow.setZero();
    colInfo->bboxHigh.setZero();
    colInfo->_50 = -FLT_MIN;
    colInfo->wallDist = -FLT_MIN;
    colInfo->floorDist = -FLT_MIN;
    colInfo->colPerpendicularity = 0.0f;
  }
  if (typeMaskOut != nullptr) {
    resetCollisionEntries(typeMaskOut);
  }
  if (swColInfo) {
    swColInfo->bboxLow.setZero();
    swColInfo->bboxHigh.setZero();
    swColInfo->dist = -FLT_MIN;
  }

  if (colInfo != nullptr) {
    DrivableColInfo* dColInfo = colInfo->drivableColInfo;
    if (colInfo->drivableColInfo != nullptr) {
      if ((dColInfo->flags & 0x100) != 0) {
        typeMask &= dColInfo->unk_807bd954();
        if ((dColInfo->flags & 0x80) != 0) {
          u32 itemStateModifierFlags = 0;
          if (CourseColManager::spInstance->checkPointPartial(
              nullptr, pos, VEC_INFINITY, KCL_ATTRIBUTE_TYPE_BIT(COL_TYPE_ITEM_STATE_MODIFIER), gColInfo, &itemStateModifierFlags, 1.0f)) {
            dColInfo->flags |= 0x400;
          }
        }
      } else {
        dColInfo->reset();
      }
    }
  }

  bool hasCourseCol = typeMask != 0 && CourseColManager::spInstance->checkSphereFullPush(nullptr, pos, prevPos, typeMask, colInfo, typeMaskOut, 1.0f, radius);
  bool hasCol = GeoObj::ObjDrivableManager::spInstance->checkSphereFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius, start) || hasCourseCol;

  if (hasCol) {
    if (colInfo != nullptr) {
      colInfo->calcTangentOff();
    }
    if (swColInfo != nullptr) {
      nw4r::math::VEC3Add(&swColInfo->tangentOff, &swColInfo->bboxLow, &swColInfo->bboxHigh);
    }
  }

  return hasCol;
}

bool CourseModel::checkPointCachedPartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, ColInfoPartial* colInfo, u32* typeMaskOut) {
  SoftWallColInfoNuller nuller;
  nuller.accessor = nullptr;
  if (this->softWallColInfo) {
    nuller.accessor = &this->softWallColInfo;
    CourseColManager::spInstance->setSoftWallColInfo(this->softWallColInfo);
  }

  SoftWallColInfo* swColInfo = this->softWallColInfo;
  if (colInfo != nullptr) {
    colInfo->bboxLow.setZero();
    colInfo->bboxHigh.setZero();
  }
  if (typeMaskOut != nullptr) {
    *typeMaskOut = 0;
  }
  if (swColInfo) {
    swColInfo->bboxLow.setZero();
    swColInfo->bboxHigh.setZero();
    swColInfo->dist = -FLT_MIN;
  }

  bool hasCourseCol = CourseColManager::spInstance->checkPointCachedPartial(nullptr, pos, prevPos, typeMask, colInfo, typeMaskOut, 1.0f);
  bool hasCol = GeoObj::ObjDrivableManager::spInstance->checkPointCachedPartial(pos, prevPos, typeMask, colInfo, typeMaskOut) || hasCourseCol;

  if (hasCol) {
    if (colInfo != nullptr) {
      nw4r::math::VEC3Add(&colInfo->tangentOff, &colInfo->bboxLow, &colInfo->bboxHigh);
    }
    if (swColInfo != nullptr) {
      nw4r::math::VEC3Add(&swColInfo->tangentOff, &swColInfo->bboxLow, &swColInfo->bboxHigh);
    }
  }

  return hasCol;
}

bool CourseModel::checkPointCachedPartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, ColInfoPartial* colInfo, u32* typeMaskOut) {
  SoftWallColInfoNuller nuller;
  nuller.accessor = nullptr;
  if (this->softWallColInfo) {
    nuller.accessor = &this->softWallColInfo;
    CourseColManager::spInstance->setSoftWallColInfo(this->softWallColInfo);
  }

  SoftWallColInfo* swColInfo = this->softWallColInfo;
  if (colInfo != nullptr) {
    colInfo->bboxLow.setZero();
    colInfo->bboxHigh.setZero();
  }
  if (typeMaskOut != nullptr) {
    resetCollisionEntries(typeMaskOut);
  }
  if (swColInfo) {
    swColInfo->bboxLow.setZero();
    swColInfo->bboxHigh.setZero();
    swColInfo->dist = -FLT_MIN;
  }

  bool hasCourseCol = CourseColManager::spInstance->checkPointCachedPartialPush(nullptr, pos, prevPos, typeMask, colInfo, typeMaskOut, 1.0f);
  bool hasCol = GeoObj::ObjDrivableManager::spInstance->checkPointCachedPartialPush(pos, prevPos, typeMask, colInfo, typeMaskOut) || hasCourseCol;

  if (hasCol) {
    if (colInfo != nullptr) {
      nw4r::math::VEC3Add(&colInfo->tangentOff, &colInfo->bboxLow, &colInfo->bboxHigh);
    }
    if (swColInfo != nullptr) {
      nw4r::math::VEC3Add(&swColInfo->tangentOff, &swColInfo->bboxLow, &swColInfo->bboxHigh);
    }
  }

  return hasCol;
}

bool CourseModel::checkPointCachedFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, ColInfo* colInfo, u32* typeMaskOut) {
  SoftWallColInfoNuller nuller;
  nuller.accessor = nullptr;
  if (this->softWallColInfo) {
    nuller.accessor = &this->softWallColInfo;
    CourseColManager::spInstance->setSoftWallColInfo(this->softWallColInfo);
  }

  SoftWallColInfo* swColInfo = this->softWallColInfo;
  if (colInfo != nullptr) {
    colInfo->bboxLow.setZero();
    colInfo->bboxHigh.setZero();
    colInfo->_50 = -FLT_MIN;
    colInfo->wallDist = -FLT_MIN;
    colInfo->floorDist = -FLT_MIN;
    colInfo->colPerpendicularity = 0.0f;
  }
  if (typeMaskOut != nullptr) {
    *typeMaskOut = 0;
  }
  if (swColInfo) {
    swColInfo->bboxLow.setZero();
    swColInfo->bboxHigh.setZero();
    swColInfo->dist = -FLT_MIN;
  }

  if (colInfo != nullptr) {
    DrivableColInfo* dColInfo = colInfo->drivableColInfo;
    if (colInfo->drivableColInfo != nullptr) {
      if ((dColInfo->flags & 0x100) != 0) {
        typeMask &= dColInfo->unk_807bd954();
        if ((dColInfo->flags & 0x80) != 0) {
          u32 itemStateModifierFlags = 0;
          if (CourseColManager::spInstance->checkPointPartial(
              nullptr, pos, VEC_INFINITY, KCL_ATTRIBUTE_TYPE_BIT(COL_TYPE_ITEM_STATE_MODIFIER), gColInfo, &itemStateModifierFlags, 1.0f)) {
            dColInfo->flags |= 0x400;
          }
        }
      } else {
        dColInfo->reset();
      }
    }
  }

  bool hasCourseCol = CourseColManager::spInstance->checkPointCachedFull(nullptr, pos, prevPos, typeMask, colInfo, typeMaskOut, 1.0f);
  bool hasCol = GeoObj::ObjDrivableManager::spInstance->checkPointCachedFull(pos, prevPos, typeMask, colInfo, typeMaskOut) || hasCourseCol;

  if (hasCol) {
    if (colInfo != nullptr) {
      colInfo->calcTangentOff();
    }
    if (swColInfo != nullptr) {
      nw4r::math::VEC3Add(&swColInfo->tangentOff, &swColInfo->bboxLow, &swColInfo->bboxHigh);
    }
  }

  return hasCol;
}

bool CourseModel::checkPointCachedFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, ColInfo* colInfo, u32* typeMaskOut) {
  SoftWallColInfoNuller nuller;
  nuller.accessor = nullptr;
  if (this->softWallColInfo) {
    nuller.accessor = &this->softWallColInfo;
    CourseColManager::spInstance->setSoftWallColInfo(this->softWallColInfo);
  }

  SoftWallColInfo* swColInfo = this->softWallColInfo;
  if (colInfo != nullptr) {
    colInfo->bboxLow.setZero();
    colInfo->bboxHigh.setZero();
    colInfo->_50 = -FLT_MIN;
    colInfo->wallDist = -FLT_MIN;
    colInfo->floorDist = -FLT_MIN;
    colInfo->colPerpendicularity = 0.0f;
  }
  if (typeMaskOut != nullptr) {
    resetCollisionEntries(typeMaskOut);
  }
  if (swColInfo) {
    swColInfo->bboxLow.setZero();
    swColInfo->bboxHigh.setZero();
    swColInfo->dist = -FLT_MIN;
  }

  if (colInfo != nullptr) {
    DrivableColInfo* dColInfo = colInfo->drivableColInfo;
    if (colInfo->drivableColInfo != nullptr) {
      if ((dColInfo->flags & 0x100) != 0) {
        typeMask &= dColInfo->unk_807bd954();
        if ((dColInfo->flags & 0x80) != 0) {
          u32 itemStateModifierFlags = 0;
          if (CourseColManager::spInstance->checkPointPartial(
              nullptr, pos, VEC_INFINITY, KCL_ATTRIBUTE_TYPE_BIT(COL_TYPE_ITEM_STATE_MODIFIER), gColInfo, &itemStateModifierFlags, 1.0f)) {
            dColInfo->flags |= 0x400;
          }
        }
      } else {
        dColInfo->reset();
      }
    }
  }

  bool hasCourseCol = CourseColManager::spInstance->checkPointCachedFullPush(nullptr, pos, prevPos, typeMask, colInfo, typeMaskOut, 1.0f);
  bool hasCol = GeoObj::ObjDrivableManager::spInstance->checkPointCachedFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut) || hasCourseCol;

  if (hasCol) {
    if (colInfo != nullptr) {
      colInfo->calcTangentOff();
    }
    if (swColInfo != nullptr) {
      nw4r::math::VEC3Add(&swColInfo->tangentOff, &swColInfo->bboxLow, &swColInfo->bboxHigh);
    }
  }

  return hasCol;
}

bool CourseModel::checkSphereCachedPartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, ColInfoPartial* colInfo, u32* typeMaskOut, f32 radius, u32 start) {
  SoftWallColInfoNuller nuller;
  nuller.accessor = nullptr;
  if (this->softWallColInfo) {
    nuller.accessor = &this->softWallColInfo;
    CourseColManager::spInstance->setSoftWallColInfo(this->softWallColInfo);
  }

  SoftWallColInfo* swColInfo = this->softWallColInfo;
  if (colInfo != nullptr) {
    colInfo->bboxLow.setZero();
    colInfo->bboxHigh.setZero();
  }
  if (typeMaskOut != nullptr) {
    *typeMaskOut = 0;
  }
  if (swColInfo) {
    swColInfo->bboxLow.setZero();
    swColInfo->bboxHigh.setZero();
    swColInfo->dist = -FLT_MIN;
  }

  bool hasCourseCol = CourseColManager::spInstance->checkSphereCachedPartial(nullptr, pos, prevPos, typeMask, colInfo, typeMaskOut, 1.0f, radius);
  bool hasCol = GeoObj::ObjDrivableManager::spInstance->checkSphereCachedPartial(pos, prevPos, typeMask, colInfo, typeMaskOut, radius, start) || hasCourseCol;

  if (hasCol) {
    if (colInfo != nullptr) {
      nw4r::math::VEC3Add(&colInfo->tangentOff, &colInfo->bboxLow, &colInfo->bboxHigh);
    }
    if (swColInfo != nullptr) {
      nw4r::math::VEC3Add(&swColInfo->tangentOff, &swColInfo->bboxLow, &swColInfo->bboxHigh);
    }
  }

  return hasCol;
}

bool CourseModel::checkSphereCachedPartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, ColInfoPartial* colInfo, u32* typeMaskOut, f32 radius, u32 start) {
  SoftWallColInfoNuller nuller;
  nuller.accessor = nullptr;
  if (this->softWallColInfo) {
    nuller.accessor = &this->softWallColInfo;
    CourseColManager::spInstance->setSoftWallColInfo(this->softWallColInfo);
  }

  SoftWallColInfo* swColInfo = this->softWallColInfo;
  if (colInfo != nullptr) {
    colInfo->bboxLow.setZero();
    colInfo->bboxHigh.setZero();
  }
  if (typeMaskOut != nullptr) {
    resetCollisionEntries(typeMaskOut);
  }
  if (swColInfo) {
    swColInfo->bboxLow.setZero();
    swColInfo->bboxHigh.setZero();
    swColInfo->dist = -FLT_MIN;
  }

  bool hasCourseCol = CourseColManager::spInstance->checkSphereCachedPartialPush(nullptr, pos, prevPos, typeMask, colInfo, typeMaskOut, 1.0f, radius);
  bool hasCol = GeoObj::ObjDrivableManager::spInstance->checkSphereCachedPartialPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius, start) || hasCourseCol;

  if (hasCol) {
    if (colInfo != nullptr) {
      nw4r::math::VEC3Add(&colInfo->tangentOff, &colInfo->bboxLow, &colInfo->bboxHigh);
    }
    if (swColInfo != nullptr) {
      nw4r::math::VEC3Add(&swColInfo->tangentOff, &swColInfo->bboxLow, &swColInfo->bboxHigh);
    }
  }

  return hasCol;
}

bool CourseModel::checkSphereCachedFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, ColInfo* colInfo, u32* typeMaskOut, f32 radius, u32 start) {
  SoftWallColInfoNuller nuller;
  nuller.accessor = nullptr;
  if (this->softWallColInfo) {
    nuller.accessor = &this->softWallColInfo;
    CourseColManager::spInstance->setSoftWallColInfo(this->softWallColInfo);
  }

  SoftWallColInfo* swColInfo = this->softWallColInfo;
  if (colInfo != nullptr) {
    colInfo->bboxLow.setZero();
    colInfo->bboxHigh.setZero();
    colInfo->_50 = -FLT_MIN;
    colInfo->wallDist = -FLT_MIN;
    colInfo->floorDist = -FLT_MIN;
    colInfo->colPerpendicularity = 0.0f;
  }
  if (typeMaskOut != nullptr) {
    *typeMaskOut = 0;
  }
  if (swColInfo) {
    swColInfo->bboxLow.setZero();
    swColInfo->bboxHigh.setZero();
    swColInfo->dist = -FLT_MIN;
  }

  if (colInfo != nullptr) {
    DrivableColInfo* dColInfo = colInfo->drivableColInfo;
    if (colInfo->drivableColInfo != nullptr) {
      if ((dColInfo->flags & 0x100) != 0) {
        typeMask &= dColInfo->unk_807bd954();
        if ((dColInfo->flags & 0x80) != 0) {
          u32 itemStateModifierFlags = 0;
          if (CourseColManager::spInstance->checkPointPartial(
              nullptr, pos, VEC_INFINITY, KCL_ATTRIBUTE_TYPE_BIT(COL_TYPE_ITEM_STATE_MODIFIER), gColInfo, &itemStateModifierFlags, 1.0f)) {
            dColInfo->flags |= 0x400;
          }
        }
      } else {
        dColInfo->reset();
      }
    }
  }

  bool hasCourseCol = CourseColManager::spInstance->checkSphereCachedFull(nullptr, pos, prevPos, typeMask, colInfo, typeMaskOut, 1.0f, radius);
  bool hasCol = GeoObj::ObjDrivableManager::spInstance->checkSphereCachedFull(pos, prevPos, typeMask, colInfo, typeMaskOut, radius, start) || hasCourseCol;

  if (hasCol) {
    if (colInfo != nullptr) {
      colInfo->calcTangentOff();
    }
    if (swColInfo != nullptr) {
      nw4r::math::VEC3Add(&swColInfo->tangentOff, &swColInfo->bboxLow, &swColInfo->bboxHigh);
    }
  }

  return hasCol;
}

bool CourseModel::checkSphereCachedFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, ColInfo* colInfo, u32* typeMaskOut, f32 radius, u32 start) {
  SoftWallColInfoNuller nuller;
  nuller.accessor = nullptr;
  if (this->softWallColInfo) {
    nuller.accessor = &this->softWallColInfo;
    CourseColManager::spInstance->setSoftWallColInfo(this->softWallColInfo);
  }

  SoftWallColInfo* swColInfo = this->softWallColInfo;
  if (colInfo != nullptr) {
    colInfo->bboxLow.setZero();
    colInfo->bboxHigh.setZero();
    colInfo->_50 = -FLT_MIN;
    colInfo->wallDist = -FLT_MIN;
    colInfo->floorDist = -FLT_MIN;
    colInfo->colPerpendicularity = 0.0f;
  }
  if (typeMaskOut != nullptr) {
    resetCollisionEntries(typeMaskOut);
  }
  if (swColInfo) {
    swColInfo->bboxLow.setZero();
    swColInfo->bboxHigh.setZero();
    swColInfo->dist = -FLT_MIN;
  }

  if (colInfo != nullptr) {
    DrivableColInfo* dColInfo = colInfo->drivableColInfo;
    if (colInfo->drivableColInfo != nullptr) {
      if ((dColInfo->flags & 0x100) != 0) {
        typeMask &= dColInfo->unk_807bd954();
        if ((dColInfo->flags & 0x80) != 0) {
          u32 itemStateModifierFlags = 0;
          if (CourseColManager::spInstance->checkPointPartial(
              nullptr, pos, VEC_INFINITY, KCL_ATTRIBUTE_TYPE_BIT(COL_TYPE_ITEM_STATE_MODIFIER), gColInfo, &itemStateModifierFlags, 1.0f)) {
            dColInfo->flags |= 0x400;
          }
        }
      } else {
        dColInfo->reset();
      }
    }
  }

  bool hasCourseCol = CourseColManager::spInstance->checkSphereCachedFullPush(nullptr, pos, prevPos, typeMask, colInfo, typeMaskOut, 1.0f, radius);
  bool hasCol = GeoObj::ObjDrivableManager::spInstance->checkSphereCachedFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius, start) || hasCourseCol;

  if (hasCol) {
    if (colInfo != nullptr) {
      colInfo->calcTangentOff();
    }
    if (swColInfo != nullptr) {
      nw4r::math::VEC3Add(&swColInfo->tangentOff, &swColInfo->bboxLow, &swColInfo->bboxHigh);
    }
  }

  return hasCol;
}
}
