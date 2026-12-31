// Reads a control file (.brctr) and sets up the layout, animations, messages and pictures of a control.
// File layout adapted from Pulsar (MIT)
#include <ui/layout/ControlLoader.hpp>

#include <stdio.h>
#include <string.h>

#include <host_system/SystemManager.hpp>
#include <system/GameScene.hpp>
#include <ui/ctrl/UIControl.hpp>

namespace UI {

ControlLoader::ControlLoader(LayoutUIControl* control) {
  mLayoutUIControl = control;
}

ControlLoader::~ControlLoader() {}

void ControlLoader::load(const char* folderName, const char* ctrName,
                         const char* variant, const char** animNames) {
  char buf[0x46];
  mLayoutUIControl->mLayout.createResourceAcccessor(folderName);
  snprintf(buf, 0x46, "%s.brctr", ctrName);
  loadBRCTR(buf);
  mLayoutUIControl->mLayout.build(getName(mBrctrRawFile->mOffsetToBLYTName));
  mLayoutUIControl->mLayout.getRootPane()->SetInfluencedAlpha(true);
  mLayoutUIControl->mAnimator.setLayout(&mLayoutUIControl->mLayout,
                                        mLayoutUIControl->mLayout.getRootPane());
  loadAnimations(animNames, ctrName, variant);
  BRCTRVariant* found = getVariant(variant);
  loadVariant(found);
  loadMessages(found);
  loadPictures(folderName, found);
}

void ControlLoader::loadBRCTR(const char* path) {
  mBrctrRawFile = static_cast<BRCTR*>(
      mLayoutUIControl->mLayout.mResources->mMultiArcResourceAccessor
          .GetResource(0x6374726c, path, nullptr));
  mAnimSubHeader = reinterpret_cast<BRCTRAnimSubHeader*>(
      reinterpret_cast<u8*>(mBrctrRawFile) +
      mBrctrRawFile->mOffsetToAnimSubHeader);
  mLayoutSubHeader = reinterpret_cast<BRCTRLayoutSubHeader*>(
      reinterpret_cast<u8*>(mBrctrRawFile) +
      mBrctrRawFile->mOffsetToLayoutSubHeader);
  mNameTable = reinterpret_cast<const char*>(mBrctrRawFile) +
               mBrctrRawFile->mOffsetToNameTable;
  mGroups = reinterpret_cast<BRCTRAnimGroup*>(
      reinterpret_cast<u8*>(mAnimSubHeader) +
      mAnimSubHeader->mFirstGroupOffset);
  mAnimations = reinterpret_cast<BRCTRAnimation*>(
      reinterpret_cast<u8*>(mAnimSubHeader) +
      mAnimSubHeader->mFirstAnimOffset);
  mVariants = reinterpret_cast<BRCTRVariant*>(
      reinterpret_cast<u8*>(mLayoutSubHeader) +
      mLayoutSubHeader->mOffsetToFirstVariant);
  mMessages = reinterpret_cast<BRCTRMessage*>(
      reinterpret_cast<u8*>(mLayoutSubHeader) +
      mLayoutSubHeader->mOffsetToFirstMessage);
  mPictures = reinterpret_cast<BRCTRPicture*>(
      reinterpret_cast<u8*>(mLayoutSubHeader) +
      mLayoutSubHeader->mOffsetToFirstPicture);
}

static inline const char* getNameAt(const char* nt, u16 off) { return nt + off; }

static inline s32 searchRefP(const char* str, const char** arr,
                             const char**& p) {
  p = arr;
  s32 idx = 0;
  for (;;) {
    const char* s = *p;
    if (s == nullptr) {
      return -1;
    }
    if (strcmp(s, str) == 0) {
      return idx;
    }
    p++;
    idx++;
  }
}

void ControlLoader::loadAnimations(const char** animNames, const char* ctrName,
                                   const char* variant) {
  struct Entry {
    s32 groupId;
    s32 arrIdx;
  };
  const char* nextName;
  const char* nameTable;
  s32 animId;
  BRCTRAnimation* anim;
  Entry* entries = new (getGameScene()->getStructHeap(0), -4)
      Entry[mAnimSubHeader->mGroupsCount];
  s32 foundGroups = 0;
  for (s32 i = 0; i < mAnimSubHeader->mGroupsCount; i++) {
    s32 r = findGroup(getName(mGroups[i].mOffsetToName), animNames,
                      &entries[i].arrIdx);
    entries[i].groupId = r;
    if (r >= 0) {
      foundGroups++;
    }
  }
  mLayoutUIControl->mAnimator.init(foundGroups);
  for (s32 i = 0; i < mAnimSubHeader->mGroupsCount; i++) {
    s32 groupId = entries[i].groupId;
    if (groupId < 0) {
      continue;
    }
    s32* animIndices = new (getGameScene()->getStructHeap(0), -4)
        s32[mGroups[i].mGroupAnimationsCount];
    s32 foundAnims = 0;
    const char** p;
    for (s32 j = 0; j < mGroups[i].mGroupAnimationsCount; j++) {
      anim = &mAnimations[mGroups[i].mFirstAnimIndex + j];
      s32 k = searchRefP(mNameTable + anim->mOffsetToName,
                         &animNames[entries[i].arrIdx + 1], p);
      animIndices[j] = k;
      if (k >= 0) {
        foundAnims++;
      }
    }
    mLayoutUIControl->mAnimator.initAnimationGroup(groupId, foundAnims);
    mLayoutUIControl->mAnimator.appendGroup(
        groupId, mNameTable + mGroups[i].mOffsetToBRLYTPaneName, mLayoutUIControl);
    for (s32 j = 0; j < mGroups[i].mGroupAnimationsCount; j++) {
      animId = animIndices[j];
      if (animId < 0) {
        continue;
      }
      anim = &mAnimations[mGroups[i].mFirstAnimIndex + j];
      nameTable = mNameTable;
      nextName = getNameAt(nameTable, anim->mOffsetToNextAnimBRLANName);
      s32 nextId = -1;
      if (nextName[0] != 0) {
        nextId = findAnimation(nextName, &animNames[entries[i].arrIdx + 1]);
      }
      mLayoutUIControl->mAnimator.loadAnimation(
          groupId, animId, nameTable + anim->mOffsetToBRLANName, nextId,
          anim->mIsAnimationReversed != 0, anim->mAnimationSpeed);
    }
    delete[] animIndices;
  }
  delete[] entries;
}

s32 ControlLoader::findGroup(const char* name, const char** animNames,
                             s32* idx) {
  const char** p = animNames;
  s32 group = 0;
  s32 i = 0;
  bool first = true;
  for (;;) {
    const char* s = *p;
    if (s == nullptr) {
      if (first) {
        return -1;
      }
      first = true;
      group++;
    } else if (first) {
      if (strcmp(s, name) == 0) {
        *idx = i;
        return group;
      }
      first = false;
    }
    p++;
    i++;
  }
}

s32 ControlLoader::findAnimation(const char* name, const char** animNames) {
  const char** p = animNames;
  s32 idx = 0;
  for (;;) {
    const char* s = *p;
    if (s == nullptr) {
      return -1;
    }
    if (strcmp(s, name) == 0) {
      return idx;
    }
    p++;
    idx++;
  }
}

BRCTRVariant* ControlLoader::getVariant(const char* variant) {
  for (s32 i = 0; i < mLayoutSubHeader->mVariantsCount; i++) {
    if (strcmp(getName(mVariants[i].mOffsetToName), variant) == 0) {
      return &mVariants[i];
    }
  }
  return mVariants;
}

void ControlLoader::loadVariant(const BRCTRVariant* v) {
  if (System::SystemManager::sInstance->mAspectRatio == 1) {
    mLayoutUIControl->mPosition.trans.x = v->mTranslation169.x;
    mLayoutUIControl->mPosition.trans.y = v->mTranslation169.y;
    mLayoutUIControl->mPosition.trans.z = v->mTranslation169.z;
    mLayoutUIControl->mPosition.scale.x = v->mScale169.x;
    mLayoutUIControl->mPosition.scale.y = v->mScale169.y;
  } else {
    mLayoutUIControl->mPosition.trans.x = v->mTranslation43.x;
    mLayoutUIControl->mPosition.trans.y = v->mTranslation43.y;
    mLayoutUIControl->mPosition.trans.z = v->mTranslation43.z;
    mLayoutUIControl->mPosition.scale.x = v->mScale43.x;
    mLayoutUIControl->mPosition.scale.y = v->mScale43.y;
  }
  mLayoutUIControl->mPosition.opacity = static_cast<u8>(v->mAlpha);
  mLayoutUIControl->mAnimated = (v->mIsAnimated != 0);
  mLayoutUIControl->mAnimationDelay = v->mAnimationDelay;
  mLayoutUIControl->solve_propagate();
}

void ControlLoader::loadMessages(const BRCTRVariant* v) {
  mLayoutUIControl->mCommonBmgs.load("Common");
  const char* bmgName = getName(mBrctrRawFile->mOffsetToBMGName);
  if (*bmgName != 0) {
    mLayoutUIControl->mCurFileBmgs.load(bmgName);
    for (s32 i = 0; i < v->mMessagesCount; i++) {
      BRCTRMessage* m = &mMessages[v->mFirstMessageIndex + i];
      const char* paneName = getName(m->mOffsetToBRLYTPaneName);
      if (paneName[0] == 0) {
        mLayoutUIControl->setMessage(m->mBmgId, nullptr);
      } else {
        mLayoutUIControl->setTextBoxMessage(paneName, m->mBmgId, nullptr);
      }
    }
  }
}

void ControlLoader::loadPictures(const char* folderName,
                                 const BRCTRVariant* v) {
  const char* picName = getName(mBrctrRawFile->mOffsetToPictureBLYTName);
  if (*picName != 0) {
    mLayoutUIControl->loadPictureLayout(folderName, picName);
    for (s32 i = 0; i < v->mPicturesCount; i++) {
      BRCTRPicture* p = &mPictures[v->mFirstPictureIndex + i];
      mLayoutUIControl->setPicturePane(getName(p->mOffsetToBRLYTPaneName),
                                       getName(p->mOffsetToSourceBRLYTPaneName));
    }
  }
}

} // namespace UI
