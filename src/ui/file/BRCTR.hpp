#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/File/BRCTR.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>


namespace UI {

struct BRCTRAnimSubHeader {
    u16 mFirstGroupOffset; //0x0
    u16 mGroupsCount; //0x2
    u16 mFirstAnimOffset; //0x4
    u16 mAnimationsCount; //0x6
};//0x8

struct BRCTRAnimGroup {
    u16 mOffsetToName;
    u16 mOffsetToBRLYTPaneName;
    u16 mFirstAnimIndex;
    u16 mGroupAnimationsCount;
}; //total 0x8

struct BRCTRAnimation {
    u16 mOffsetToName;
    u16 mOffsetToBRLANName;
    u16 mOffsetToNextAnimBRLANName;
    u16 mIsAnimationReversed;
    f32 mAnimationSpeed;
}; //total 0xC

struct BRCTRLayoutSubHeader {
    u16 mOffsetToFirstVariant;
    u16 mVariantsCount;
    u16 mOffsetToFirstMessage;
    u16 mMessagesCount;
    u16 mOffsetToFirstPicture;
    u16 mPicturesCount;
}; //total size 0xC

struct BRCTRVariant {
    u16 mOffsetToName;
    u16 mAlpha;
    u16 mIsAnimated;
    u16 padding;
    f32 mAnimationDelay;
    EGG::Vector3f mTranslation43;
    EGG::Vector2f mScale43;
    EGG::Vector3f mTranslation169;
    EGG::Vector2f mScale169;
    u16 mFirstMessageIndex;
    u16 mMessagesCount;
    u16 mFirstPictureIndex;
    u16 mPicturesCount;
}; //total size 0x3C

struct BRCTRMessage {
    u16 mOffsetToBRLYTPaneName;
    u16 mOffsetToName;
    u32 mBmgId;
}; //total size 0x8

struct BRCTRPicture {
    u16 mOffsetToBRLYTPaneName;
    u16 mOffsetToSourceBRLYTPaneName;
}; //total size 0x4

struct BRCTRHeader {
    char mMagic[4]; //bctr
    u16 mSubHeaderCount;
    u16 mOffsetToBLYTName;
    u16 mOffsetToBMGName;
    u16 mOffsetToPictureBLYTName;
    u16 mOffsetToAnimSubHeader;
    u16 mOffsetToLayoutSubHeader; //0xe
    u16 mOffsetToNameTable; //0x10
    u8 padding[2];
}; //0x14

typedef BRCTRHeader BRCTR;

} // namespace UI
