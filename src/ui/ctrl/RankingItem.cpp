// The Miis on the time axis of a ranking page, the labels of the axis and the windows that show whose Mii it is.
// Class layouts adapted from Pulsar (MIT, Copyright (c) 2023 MelgMKW).

#define VEC2_DTOR_INLINE

#include <system/Nwc24Manager.hpp>
#include <system/SaveDataManager.hpp>
#include <ui/FriendList.hpp>
#include <ui/Page.hpp>
#include <ui/UITypes.hpp>
#include <ui/ctrl/RankingGraphControl.hpp>
#include <ui/ctrl/RankingItem.hpp>
#include <ui/layout/ControlLoader.hpp>
#include <ui/page/Other/GhostManager.hpp>
#include <ui/page/Other/GhostRankings.hpp>
#include <ui/section/Section.hpp>
#include <ui/section/SectionMgr.hpp>
#include <util/Random.hpp>

#pragma legacy_struct_alignment off

using System::License;
using System::RawMii;
using System::SaveDataManager;

extern "C" {
// ControlManipulator::setAction. The inline method of ManipulatorHandlers.hpp would move the vtable of the holders.
void ControlInputManager_setHandler(UI::ControlManipulator* manipulator, s32 action,
                                    const UI::PtmfHolderBase_2A<void, u32, u32>& handler, bool repeatable);
bool FriendList_isFriendStatusLessThan25(UI::FriendList* list, u32 friendIdx); // is it a friend whose data has arrived
s32 isFastStaffGhostUnlocked(s32 courseId);
EGG::Vector2f Vec2_multiplyByScalar(const EGG::Vector2f& vector, f32 scale);
}

inline EGG::Vector2f::~Vector2f() {}

#define PI 3.1415927f

namespace UI {

RankingSettings sRankingSettings;

// A Mii that is aligned like the records of the server.
struct AlignedMii {
    u32 words[0x13];
};

NW4R_UT_RTTI_DEF_DERIVED(RankingItem, LayoutUIControl);
NW4R_UT_RTTI_DEF_DERIVED(RankingItemSelectable, RankingItem);
NW4R_UT_RTTI_DEF_DERIVED(RankingItemStranger, RankingItem);
NW4R_UT_RTTI_DEF_DERIVED(RankingRuler, LayoutUIControl);
NW4R_UT_RTTI_DEF_DERIVED(RankingWindow, LayoutUIControl);

RankingSettings::RankingSettings() {
    mHalfWidth = 250.0f;
    mWidthPerItemWithoutTime = 10.0f;
    mTop = 210.0f;
    mBottom = 15.0f;
    mStartX = -360.0f;
    mStartSpread = 32.0f;
    mArrivalDistance = 16.0f;
    mMaxSpeed = 5.0f;
    mMinSpeed = 0.05f;
    mAcceleration = 0.2f;
    mTurnSpeed = 0.2f;
    mFastDistance = 2500.0f;
    mSlowDistance = 1600.0f;
    mSelectableSelectableDistance = 1600.0f;
    mSelectableStrangerDistance = 900.0f;
    mStrangerSelectableDistance = 900.0f;
    mStrangerStrangerDistance = 900.0f;
    mSelectableSelectableAngle = PI;
    mSelectableStrangerAngle = 2.0f;
    mStrangerSelectableAngle = 1.7f;
    mStrangerStrangerAngle = 1.7f;
    mSelectableSelectableTurn = 0.12f;
    mSelectableStrangerTurn = 0.02f;
    mStrangerSelectableTurn = 0.1f;
    mStrangerStrangerTurn = 0.05f;
    mPushDistance = 1600.0f;
    mPushStrength = 10.0f;
    mFadeSpeed = 0x10;
    mSpread[0] = 15;
    mSpread[1] = 20;
    mSpread[2] = 26;
    mSpread[3] = 28;
    mSpread[4] = 26;
    mSpread[5] = 20;
    mSpread[6] = 15;
}

const char* RankingItem::getTypeName() const {
    return "RankingItem";
}

RankingItem::RankingItem() {
    disable();
}

RankingItem::~RankingItem() {}

void RankingItem::finishLoad(s32 kind, s32 id, s32 miiIndex) {
    mGraph = dynamicCast<RankingGraphControl>(dynamicCast<LayoutUIControl>(getParent()));
    mNullAll = getPaneByName("null_all");
    mNullAll->SetInfluencedAlpha(true);
    mKind = kind;
    mId = id;
    mMiiIndex = miiIndex;
    if (miiIndex >= 0) {
        setMiiPane("mii", mGraph->mMiis, miiIndex, 6);
        nw4r::lyt::Pane* outline = getPaneByName("mii_fuchi");
        if (outline) {
            setMiiPane("mii_fuchi", mGraph->mMiis, mMiiIndex, 6);
        }
        nw4r::lyt::Pane* shadow = getPaneByName("mii_shadow");
        if (shadow) {
            setMiiPane("mii_shadow", mGraph->mMiis, mMiiIndex, 6);
        }
    }
    disable();
}

void RankingItem::onUpdate() {
    switch (mState) {
    case STATE_WALKING:
    case STATE_ARRIVED:
    case STATE_FADING: {
        f32 oldX = mWalkPosition.x;
        EGG::Vector2f step(mSpeed * EGG::Mathf::cos(mDirection), mSpeed * EGG::Mathf::sin(mDirection));
        mWalkPosition.x += step.x;
        mWalkPosition.y += step.y;
        mNullAll->SetTranslate(EGG::Vector3f(mWalkPosition.x, mWalkPosition.y, 0.0f));

        if (mState == STATE_WALKING) {
            Pages::RankingGraph* page = dynamicCast<Pages::RankingGraph>(getPage());
            if (oldX < -290.0f && mWalkPosition.x >= -290.0f) {
                if (!page->mHasSomebodyEntered) {
                    u32 soundId = 0x21;
                    switch (page->mArea) {
                    case AREA_CONTINENT:
                        soundId = 0x22;
                        break;
                    case AREA_WORLD:
                        soundId = 0x23;
                        break;
                    }
                    playSound(soundId, -1);
                    page->mHasSomebodyEntered = true;
                }
                playSound(0x24, -1);
            }
        } else if (mState == STATE_ARRIVED && !mHasArrivalSoundPlayed) {
            playSound(mKind + 0x25, (s32)mWalkPosition.x);
            mHasArrivalSoundPlayed = true;
        }
        break;
    }
    }

    switch (mState) {
    case STATE_WALKING: {
        f32 distance = mTarget.x - mWalkPosition.x;
        if (distance > -sRankingSettings.mArrivalDistance && distance < sRankingSettings.mArrivalDistance) {
            mState = STATE_ARRIVED;
        }
        break;
    }
    case STATE_FADING:
        if (mNullAll->mAlpha == 0) {
            mState = STATE_HIDDEN;
            mIsHidden = true;
        }
        break;
    }

    switch (mState) {
    case STATE_WALKING:
    case STATE_ARRIVED:
    case STATE_FADING: {
        EGG::Vector2f delta = mTarget - mWalkPosition;
        f32 direction = EGG::Mathf::atan2(delta.y, delta.x);
        f32 turn = direction - mDirection;
        while (turn >= PI) {
            turn -= 2.0f * PI;
        }
        while (turn < -PI) {
            turn += 2.0f * PI;
        }
        if (turn > -PI / 2.0f && turn < PI / 2.0f) {
            if (turn > sRankingSettings.mTurnSpeed) {
                mDirection += sRankingSettings.mTurnSpeed;
            } else if (turn < sRankingSettings.mTurnSpeed) {
                mDirection -= sRankingSettings.mTurnSpeed;
            } else {
                mDirection = direction;
            }
            f32 distance = delta.x * delta.x + delta.y * delta.y;
            if (distance < sRankingSettings.mSlowDistance) {
                mSpeed -= sRankingSettings.mAcceleration;
                if (mSpeed < sRankingSettings.mMinSpeed) {
                    mSpeed = sRankingSettings.mMinSpeed;
                }
            } else if (distance > sRankingSettings.mFastDistance) {
                mSpeed += sRankingSettings.mAcceleration;
                if (mSpeed > sRankingSettings.mMaxSpeed) {
                    mSpeed = sRankingSettings.mMaxSpeed;
                }
            }
        } else {
            if (mTurnsRight) {
                mDirection -= sRankingSettings.mTurnSpeed;
            } else {
                mDirection += sRankingSettings.mTurnSpeed;
            }
            Util::Random random;
            if (random.nextF32(32.0f) < 1.0f) {
                mTurnsRight = !mTurnsRight;
            }
            mSpeed -= sRankingSettings.mAcceleration;
            if (mSpeed < sRankingSettings.mMinSpeed) {
                mSpeed = sRankingSettings.mMinSpeed;
            }
        }
        break;
    }
    }

    if (mState == STATE_FADING) {
        s32 alpha = mNullAll->mAlpha - sRankingSettings.mFadeSpeed;
        mNullAll->SetAlpha(alpha > 0 ? alpha : 0);
    }
}

void RankingItem::place(f32 x, f32 y) {
    mTarget.x = x;
    mTarget.y = y;
    mPlace.x = x;
    mPlace.y = y;
}

void RankingItem::disable() {
    mState = STATE_HIDDEN;
    mIsHidden = true;
}

void RankingItem::enable() {
    mState = STATE_WAITING;
    mHasArrivalSoundPlayed = false;
}

void RankingItem::appear() {
    mState = STATE_WALKING;
    mWalkPosition.x = sRankingSettings.mStartX;
    Util::Random random;
    mWalkPosition.y = (mTarget.y - sRankingSettings.mStartSpread) + random.nextF32(2.0f * sRankingSettings.mStartSpread);
    if (mWalkPosition.y < sRankingSettings.mBottom) {
        mWalkPosition.y = sRankingSettings.mBottom;
    } else if (mWalkPosition.y > sRankingSettings.mTop) {
        mWalkPosition.y = sRankingSettings.mTop;
    }
    mDirection = PI;
    mSpeed = sRankingSettings.mMaxSpeed;
    mTurnsRight = random.nextF32(2.0f) < 1.0f;
    mNullAll->SetAlpha(0xff);
    mIsHidden = false;
}

void RankingItem::makeAccessible() {}

void RankingItem::disappear() {
    switch (mState) {
    case STATE_WAITING:
        mState = STATE_HIDDEN;
        break;
    case STATE_WALKING:
    case STATE_ARRIVED:
        mState = STATE_FADING;
        break;
    }
}

BOOL RankingItem::isReady() {
    switch (mState) {
    case STATE_HIDDEN:
        return FALSE;
    case STATE_WAITING:
        return mMiiIndex >= 0 ? mGraph->mMiis.hasMiiTexObjs(mMiiIndex) : TRUE;
    case STATE_WALKING:
    case STATE_ARRIVED:
    case STATE_FADING:
        return TRUE;
    }
    return FALSE;
}

static inline f32 getDirection(const EGG::Vector2f& vector) {
    return EGG::Mathf::atan2(vector.y, vector.x);
}

void RankingItem::steer(RankingItem& other, f32 distance, f32 angle, f32 turn) {
    EGG::Vector2f delta = other.mWalkPosition - mWalkPosition;
    if (delta.x * delta.x + delta.y * delta.y > distance) {
        return;
    }
    f32 direction = getDirection(delta) - mDirection;
    while (direction >= PI) {
        direction -= 2.0f * PI;
    }
    while (direction < -PI) {
        direction += 2.0f * PI;
    }
    if (direction < -angle || direction > angle) {
        return;
    }
    if (direction > 0.0f) {
        mDirection -= turn;
    } else {
        mDirection += turn;
    }
}

const char* RankingItemSelectable::getTypeName() const {
    return "RankingItemSelectable";
}

RankingItemSelectable::RankingItemSelectable()
    : mOnSelectHandler(this, &RankingItemSelectable::onSelect),
      mOnDeselectHandler(this, &RankingItemSelectable::onDeselect),
      mOnClickHandler(this, &RankingItemSelectable::onClick) {}

RankingItemSelectable::~RankingItemSelectable() {}

void RankingItemSelectable::load(s32 kind, s32 id, s32 miiIndex, bool isClickable) {
    const char* name;
    switch (kind) {
    case KIND_LICENSE:
        name = "RankingItemMyself";
        break;
    case KIND_OTHER_LICENSE:
        name = "RankingItemSelectable";
        break;
    case KIND_FRIEND:
        name = "RankingItemSelectable";
        break;
    case KIND_RECORD:
        name = "RankingItemSelectable";
        break;
    case KIND_CHANNEL_GHOST:
        name = "RankingItemSelectable";
        break;
    case KIND_COACH:
        name = "RankingItemCoach";
        break;
    case KIND_TOP10:
        name = "RankingItemTop10";
        break;
    case KIND_STAFF:
        name = "RankingItemSelectable";
        break;
    }
    {
        ControlLoader loader(this);
        const char* animNames[] = {
            "Select", "Free", "FreeToSelect", "Select", "SelectToFree", nullptr,
            "SelectIn", "SelectIn", "SelectStop", nullptr,
            "OK", "OK", "OKStop", nullptr,
            nullptr,
        };
        loader.load("ranking", name, "RankingItem", animNames);
        mAnimator.getAnimationGroupById(0).playAnimationAtFrame(0, 0.0f);
        mAnimator.getAnimationGroupById(1).playAnimationAtFrame(1, 0.0f);
        mAnimator.getAnimationGroupById(2).playAnimationAtFrame(1, 0.0f);
    }
#pragma legacy_struct_alignment on // copies the Mii byte by byte
    finishLoad(kind, id, miiIndex);

    mManipulator.mBoundingBox.mTouchPane = dynamicCast<nw4r::lyt::Bounding>(getPaneByName("touch"));
    mManipulator.mBoundingBox.mOnSelectControlHandler = &mOnSelectHandler;
    mManipulator.mBoundingBox.mOnDeselectControlHandler = &mOnDeselectHandler;
    mManipulator.init(0, false, false);
    if (isClickable) {
        ControlInputManager_setHandler(&mManipulator, FORWARD_PRESS, mOnClickHandler, false);
    }
    mManipulator.setEnabledHudSlots(0);
    dynamicCast<ControlsManipulatorManager>(getPage()->mManipulatorManager)->addControlManipulator(&mManipulator);

    switch (kind) {
    case KIND_LICENSE: {
        License* license = SaveDataManager::spInstance->getCurrentLicense();
        mGraph->mMiis.loadMii(mMiiIndex, reinterpret_cast<const RFLCreateID*>(&license->miiId()));
        break;
    }
    case KIND_OTHER_LICENSE:
        if (SaveDataManager::spInstance->hasLicense(mId)) {
            License* license = SaveDataManager::spInstance->getLicense((u8)mId);
            if (license) {
                mGraph->mMiis.loadMii(mMiiIndex, reinterpret_cast<const RFLCreateID*>(&license->miiId()));
            }
        }
        break;
    case KIND_FRIEND:
        if (FriendList_isFriendStatusLessThan25(SectionMgr::sInstance->mCurSection->mFriendList, mId)) {
            RawMii mii = SectionMgr::sInstance->mCurSection->mFriendList->getFriend(mId)->mData.mMii;
            mGraph->mMiis.loadMii(mMiiIndex, reinterpret_cast<const RFLStoreData*>(&mii));
        }
        break;
    }
}

#pragma legacy_struct_alignment off
void RankingItemSelectable::initSelf() {
    mManipulator.setEnabledHudSlots(0);
    mAnimator.getAnimationGroupById(0).playAnimationAtFrame(0, 0.0f);
    mAnimator.getAnimationGroupById(1).playAnimationAtFrame(1, 0.0f);
    mAnimator.getAnimationGroupById(2).playAnimationAtFrame(1, 0.0f);
    updateDrawPriority(false);
}

void RankingItemSelectable::disable() {
    RankingItem::disable();
    mManipulator.setEnabledHudSlots(0);
}

#pragma legacy_struct_alignment on // copies the Miis byte by byte
void RankingItemSelectable::enable() {
    RankingItem::enable();
    mManipulator.setEnabledHudSlots(0);
    switch (mKind) {
    case KIND_FRIEND:
        if (!mGraph->mMiis.hasMii(mMiiIndex)) {
            if (FriendList_isFriendStatusLessThan25(SectionMgr::sInstance->mCurSection->mFriendList, mId)) {
                RawMii mii = SectionMgr::sInstance->mCurSection->mFriendList->getFriend(mId)->mData.mMii;
                mGraph->mMiis.loadMii(mMiiIndex, reinterpret_cast<const RFLStoreData*>(&mii));
            }
        }
        break;
    case KIND_RECORD: {
        s32 region;
        switch (mGraph->mArea) {
        case AREA_WORLD:
            region = REGION_WORLD;
            break;
        case AREA_CONTINENT:
            region = REGION_OWN;
            break;
        }
        AlignedMii mii;
        if (dynamicCast<RankingGraphControlTimeAttack>(mGraph)) {
            SaveDataManager::spInstance->getGlobalSave().getRecordMii((System::CourseId)mGraph->mCourseId, region,
                                                                        reinterpret_cast<RawMii*>(&mii));
        } else if (dynamicCast<RankingGraphControlEvent>(mGraph)) {
            System::CompetitionWrapper competition;
            getCompetitionWrapper(System::ptr_Nwc24Manager, &competition);
            if (competition.competitionId == mGraph->mCourseId) {
                SaveDataManager::spInstance->getGlobalSave().getCompetitionRecordMii(
                    region, reinterpret_cast<RawMii*>(&mii));
            } else {
                s32 region;
                switch (mGraph->mArea) {
                case AREA_WORLD:
                    region = REGION_WORLD;
                    break;
                case AREA_CONTINENT:
                    region = REGION_OWN;
                    break;
                }
                RankingRecord record;
                if (fn_1_15B504(System::ptr_Nwc24Manager, mGraph->mCourseId, region, &record, nullptr)) {
                    mii = reinterpret_cast<const AlignedMii&>(record.mBestMii);
                }
            }
        }
        mGraph->mMiis.loadMii(mMiiIndex, reinterpret_cast<const RFLStoreData*>(&mii));
        break;
    }
    case KIND_CHANNEL_GHOST: {
        const ChannelGhostList* ghosts = ServerMgr_getSpecialGhostInfo(System::ptr_Nwc24Manager);
        const ChannelGhost* ghost = nullptr;
        for (s32 i = 0; i < ghosts->mCount; i++) {
            const ChannelGhost& candidate = ghosts->mGhosts[i];
            if (candidate.mCourseId == mGraph->mCourseId) {
                ghost = &ghosts->mGhosts[i];
                break;
            }
        }
        mGraph->mMiis.loadMii(mMiiIndex, reinterpret_cast<const RFLStoreData*>(&ghost->mMii));
        break;
    }
    case KIND_STAFF: {
        Pages::GhostManager* ghostManager =
            dynamicCast<Pages::GhostManager>(SectionMgr::sInstance->mCurSection->mPages[PAGE_GHOST_MANAGER]);
        s32 courseId = mGraph->mCourseId;
        const GhostData* ghost;
        if (isFastStaffGhostUnlocked(courseId) == 2) {
            ghost = ghostManager->getGhostData(GHOST_EXPERT_STAFF, 0, (CourseId)courseId);
        } else {
            ghost = ghostManager->getGhostData(GHOST_EASY_STAFF, 0, (CourseId)courseId);
        }
        mGraph->mMiis.loadMii(mMiiIndex, reinterpret_cast<const RFLStoreData*>(&ghost->mMii));
        break;
    }
    }
}

#pragma legacy_struct_alignment off
void RankingItemSelectable::makeAccessible() {
    if (mState != STATE_HIDDEN) {
        mManipulator.setEnabledHudSlots(1);
    }
}

void RankingItemSelectable::disappear() {
    RankingItem::disappear();
    mManipulator.setEnabledHudSlots(0);
}

void RankingItemSelectable::steerAway(RankingItem& other) {
    other.steerAwayFromSelectable(*this);
}

void RankingItemSelectable::steerAwayFromSelectable(RankingItem& other) {
    steer(other, sRankingSettings.mSelectableSelectableDistance, sRankingSettings.mSelectableSelectableAngle,
          sRankingSettings.mSelectableSelectableTurn);
}

void RankingItemSelectable::steerAwayFromStranger(RankingItem& other) {
    steer(other, sRankingSettings.mSelectableStrangerDistance, sRankingSettings.mSelectableStrangerAngle,
          sRankingSettings.mSelectableStrangerTurn);
}

void RankingItemSelectable::pushApart(RankingItem& other) {
    other.pushApartFromSelectable(*this);
}

static inline bool haveTimes(const RankingItem& item, const RankingItem& other) {
    return item.mTime > 0 && other.mTime > 0;
}

static inline bool isSlowerThan(const RankingItem& item, const RankingItem& other) {
    return haveTimes(item, other) && item.mTime > other.mTime;
}

static inline bool isOnlyOtherTimed(const RankingItem& item, const RankingItem& other) {
    return item.mTime < 0 && other.mTime > 0;
}

static inline void keepOnGraph(EGG::Vector2f* position) {
    f32 x = position->x;
    f32 halfWidth = sRankingSettings.mHalfWidth;
    if (x < -halfWidth) {
        x = -halfWidth;
    } else if (x > halfWidth) {
        x = halfWidth;
    }
    position->x = x;

    f32 top = sRankingSettings.mTop;
    f32 y = position->y;
    f32 bottom = sRankingSettings.mBottom;
    if (y < bottom) {
        y = bottom;
    } else if (y > top) {
        y = top;
    }
    position->y = y;
}

void RankingItemSelectable::pushApartFromSelectable(RankingItem& other) {
    EGG::Vector2f delta = other.mTarget - mTarget;
    f32 distance = delta.x * delta.x + delta.y * delta.y;
    // The faster Mii stands on the right, and one with a time to the right of one without.
    bool isSlower = isSlowerThan(other, *this) || isOnlyOtherTimed(other, *this);
    bool isLeft = other.mTarget.x < mTarget.x;
    if (isLeft != isSlower) {
        f32 x = other.mTarget.x;
        other.mTarget.x = mTarget.x;
        mTarget.x = x;
        delta.x = -delta.x;
    }
    if (distance > sRankingSettings.mPushDistance) {
        return;
    }
    f32 minimum = -1.0f;
    if (delta.x > minimum && delta.x < 1.0f) {
        delta.x = mPlace.x < other.mPlace.x ? 1.0f : minimum;
    }
    if (delta.y > -1.0f && delta.y < 1.0f) {
        if (mPlace.y < other.mPlace.y) {
            delta.y = 1.0f;
        } else {
            delta.y = -1.0f;
        }
    }
    f32 length = EGG::Mathf::sqrt(delta.x * delta.x + delta.y * delta.y);
    EGG::Vector2f push = Vec2_multiplyByScalar(delta, sRankingSettings.mPushStrength / length);
    other.mTarget.x += push.x;
    other.mTarget.y += push.y;
    mTarget.x -= push.x;
    mTarget.y -= push.y;
    keepOnGraph(&other.mTarget);
    keepOnGraph(&mTarget);
}

void RankingItemSelectable::pushApartFromStranger(RankingItem& other) {}

void RankingItemSelectable::onSelect(u32 hudSlotId, u32 childId) {
    AnimationGroup& group = mAnimator.getAnimationGroupById(0);
    switch (group.mCurAnimation) {
    case 0:
        group.playAnimationAtFrame(1, 0.0f);
        break;
    case 3:
        group.playAnimationAtPercent(1, 1.0f - group.getPercent(group.mCurAnimation));
        break;
    }
    mAnimator.getAnimationGroupById(1).playAnimationAtFrame(0, 0.0f);
    updateDrawPriority(true);

    RankingWindow* window = mGraph->getWindow(mKind);
    {
        Text::Info info;
        if (mMiiIndex >= 0) {
            info.mMiis[0] = mGraph->mMiis.getMii(mMiiIndex);
        }
        if (mTime >= 0) {
            info.mIntToPass[0] = mTime / 60000;
            info.mIntToPass[1] = mTime / 1000 % 60;
            info.mIntToPass[2] = mTime % 1000;
        }
        u32 nameMessage = 0;
        u32 timeMessage = 0;
        switch (mKind) {
        case KIND_LICENSE:
        case KIND_OTHER_LICENSE:
        case KIND_FRIEND:
        case KIND_CHANNEL_GHOST:
        case KIND_STAFF:
            nameMessage = 0x251d;
            timeMessage = mTime < 0 ? 0x17a5 : 0x17a4;
            break;
        case KIND_RECORD:
            switch (mGraph->mArea) {
            case AREA_CONTINENT:
                nameMessage = 0x17a6;
                break;
            case AREA_WORLD:
                nameMessage = 0x17a7;
                break;
            }
            timeMessage = 0x17a4;
            break;
        case KIND_COACH:
            nameMessage = 0x17a8;
            timeMessage = 0;
            break;
        case KIND_TOP10:
            switch (mGraph->mArea) {
            case AREA_FRIENDS:
                nameMessage = 0x1782;
                timeMessage = 0x1783;
                break;
            case AREA_CONTINENT:
                nameMessage = 0x1784;
                timeMessage = 0x1785;
                break;
            case AREA_WORLD:
                nameMessage = 0x1786;
                timeMessage = 0x1787;
                break;
            }
            break;
        }

        s32 rank = 7;
        if (mTime >= 0) {
            RankingRecord record;
            if (dynamicCast<RankingGraphControlTimeAttack>(mGraph)) {
                const s32 courseId = mGraph->mCourseId;
                if (!fn_1_15B23C(System::ptr_Nwc24Manager, courseId, REGION_WORLD, &record)) {
                    dynamicCast<RankingGraphControlTimeAttack>(mGraph)->readDummyDistribution(courseId, REGION_WORLD,
                                                                                             &record);
                }
            } else if (dynamicCast<RankingGraphControlEvent>(mGraph)) {
                fn_1_15B504(System::ptr_Nwc24Manager, mGraph->mCourseId, REGION_WORLD, &record, nullptr);
            }
            u32 best = record.mBest.toMilliseconds();
            u32 step = (record.mAverage.toMilliseconds() - best) * 2 / 5;
            u32 time = mTime;
            if (time < best + step) {
                rank = 3;
            } else if (time < best + step * 2) {
                rank = 4;
            } else if (time < best + step * 3) {
                rank = 5;
            } else if (time < best + step * 4) {
                rank = 6;
            } else {
                rank = 7;
            }
        }
        window->show(mWalkPosition, nameMessage, timeMessage, &info, rank);
    }

    {
        Pages::RankingGraph* page = dynamicCast<Pages::RankingGraph>(getPage());
        Text::Info info;
        if (mMiiIndex >= 0) {
            info.mMiis[0] = mGraph->mMiis.getMii(mMiiIndex);
        }
        u32 message = 0;
        if (dynamicCast<RankingGraphControlTimeAttack>(mGraph)) {
            switch (mKind) {
            case KIND_LICENSE:
                message = 0x186a;
                break;
            case KIND_OTHER_LICENSE:
            case KIND_FRIEND:
            case KIND_CHANNEL_GHOST:
                message = 0x186b;
                break;
            case KIND_RECORD:
                switch (mGraph->mArea) {
                case AREA_CONTINENT:
                    message = 0x186c;
                    break;
                case AREA_WORLD:
                    message = 0x186d;
                    break;
                }
                break;
            case KIND_COACH:
                message = 0x186e;
                break;
            case KIND_TOP10:
                switch (mGraph->mArea) {
                case AREA_FRIENDS:
                    message = 0x186f;
                    break;
                case AREA_CONTINENT:
                    message = 0x1870;
                    break;
                case AREA_WORLD:
                    message = 0x1871;
                    break;
                }
                break;
            case KIND_STAFF:
                message = 0x1872;
                break;
            }
        } else if (dynamicCast<RankingGraphControlEvent>(mGraph)) {
            switch (mKind) {
            case KIND_LICENSE:
            case KIND_OTHER_LICENSE:
            case KIND_FRIEND:
                message = 0x1873;
                break;
            case KIND_RECORD:
                switch (mGraph->mArea) {
                case AREA_CONTINENT:
                    message = 0x1874;
                    break;
                case AREA_WORLD:
                    message = 0x1875;
                    break;
                }
                break;
            case KIND_TOP10:
                switch (mGraph->mArea) {
                case AREA_FRIENDS:
                    message = 0x186f;
                    break;
                case AREA_CONTINENT:
                    message = 0x1870;
                    break;
                case AREA_WORLD:
                    message = 0x1871;
                    break;
                }
                break;
            }
        }
        page->setInstruction(message, &info);
    }
    playSound(mKind + 0x2e, hudSlotId);
}

void RankingItemSelectable::onDeselect(u32 hudSlotId, u32 childId) {
    AnimationGroup& group = mAnimator.getAnimationGroupById(0);
    switch (group.mCurAnimation) {
    case 1:
        group.playAnimationAtPercent(3, 1.0f - group.getPercent(group.mCurAnimation));
        break;
    case 2:
        group.playAnimationAtFrame(3, 0.0f);
        break;
    }
    updateDrawPriority(false);
    mGraph->getWindow(mKind)->hide();
    dynamicCast<Pages::RankingGraph>(getPage())->setInstruction(0, nullptr);
}

void RankingItemSelectable::onClick(u32 hudSlotId, u32 childId) {
    mAnimator.getAnimationGroupById(1).playAnimationAtFrame(0, 0.0f);
    mAnimator.getAnimationGroupById(2).playAnimationAtFrame(0, 0.0f);
    Pages::RankingGraph* page = dynamicCast<Pages::RankingGraph>(getPage());
    AnimationGroup& group = mAnimator.getAnimationGroupById(2);
    f32 delay = group.mAnimations[0].mTransform->GetFrameSize() / group.mAnimations[0].mSpeed;
    switch (mKind) {
    case KIND_LICENSE:
    case KIND_OTHER_LICENSE:
    case KIND_FRIEND:
    case KIND_RECORD:
    case KIND_CHANNEL_GHOST:
    case KIND_COACH:
    case KIND_STAFF: {
        s32 licenseId = SaveDataManager::spInstance->getCurrentLicenseId();
        s32 type;
        switch (mKind) {
        case KIND_LICENSE:
            type = 1;
            break;
        case KIND_OTHER_LICENSE:
            type = 1;
            licenseId = mId;
            break;
        case KIND_FRIEND:
            type = mId + 7;
            break;
        case KIND_RECORD:
            switch (mGraph->mArea) {
            case AREA_WORLD:
                type = 2;
                break;
            case AREA_CONTINENT:
                type = 3;
                break;
            }
            break;
        case KIND_CHANNEL_GHOST:
            type = 5;
            break;
        case KIND_COACH:
            type = 4;
            break;
        case KIND_STAFF:
            type = isFastStaffGhostUnlocked(mGraph->mCourseId) == 2 ? GHOST_EXPERT_STAFF : GHOST_EASY_STAFF;
            break;
        }
        page->openGhost(type, licenseId, mMiiIndex, delay);
        break;
    }
    case KIND_TOP10:
        page->openDetail(delay);
        break;
    }
    playSound(0x36, hudSlotId);
}

void RankingItemSelectable::updateDrawPriority(bool isSelected) {
    f32 priority;
    switch (mKind) {
    case KIND_LICENSE:
        priority = 10.0f;
        break;
    case KIND_OTHER_LICENSE:
        priority = 9.0f;
        break;
    case KIND_FRIEND:
        priority = 8.0f;
        break;
    case KIND_RECORD:
        priority = 7.0f;
        break;
    case KIND_CHANNEL_GHOST:
        priority = 6.0f;
        break;
    case KIND_COACH:
        priority = 5.0f;
        break;
    case KIND_TOP10:
        priority = 4.0f;
        break;
    case KIND_STAFF:
        priority = 3.0f;
        break;
    default:
        priority = 1.0f;
        break;
    }
    if (isSelected) {
        priority += 10.0f;
    }
    mDrawPriority = priority;
}

const char* RankingItemStranger::getTypeName() const {
    return "RankingItemStranger";
}

RankingItemStranger::RankingItemStranger() {}

RankingItemStranger::~RankingItemStranger() {}

void RankingItemStranger::load(s32 kind, s32 id, s32 miiIndex) {
    {
        ControlLoader loader(this);
        loader.load("ranking", "RankingItemStranger", "RankingItem", nullptr);
    }
    finishLoad(kind, id, miiIndex);
}

void RankingItemStranger::enable() {
    RankingItem::enable();
    mGraph->mMiis.loadGeneratedMii(mMiiIndex, mGraph->mArea == AREA_WORLD);
}

void RankingItemStranger::steerAway(RankingItem& other) {
    other.steerAwayFromStranger(*this);
}

void RankingItemStranger::steerAwayFromSelectable(RankingItem& other) {
    steer(other, sRankingSettings.mStrangerSelectableDistance, sRankingSettings.mStrangerSelectableAngle,
          sRankingSettings.mStrangerSelectableTurn);
}

void RankingItemStranger::steerAwayFromStranger(RankingItem& other) {
    steer(other, sRankingSettings.mStrangerStrangerDistance, sRankingSettings.mStrangerStrangerAngle,
          sRankingSettings.mStrangerStrangerTurn);
}

void RankingItemStranger::pushApart(RankingItem& other) {}

void RankingItemStranger::pushApartFromSelectable(RankingItem& other) {}

void RankingItemStranger::pushApartFromStranger(RankingItem& other) {}

const char* RankingRuler::getTypeName() const {
    return "RankingRuler";
}

RankingRuler::RankingRuler() {}

RankingRuler::~RankingRuler() {}

void RankingRuler::load() {
    ControlLoader loader(this);
    const char* animNames[] = {nullptr, nullptr};
    loader.load("ranking", "RankingTimeRuler", "TimeRuler", animNames);
    mIsHidden = true;
}

void RankingRuler::initSelf() {
    mIsHidden = true;
}

void RankingRuler::showTime(s32 time, bool hasMilliseconds, f32 x) {
    nw4r::lyt::Pane* pane = getPaneByName("null_all");
    EGG::Vector2f position(x, 0.0f);
    pane->SetTranslate(EGG::Vector3f(position.x, position.y, 0.0f));
    Text::Info info;
    info.mIntToPass[0] = time / 60000;
    info.mIntToPass[1] = time / 1000 % 60;
    if (hasMilliseconds) {
        info.mIntToPass[2] = time % 1000;
        setMessage(0x17a4, &info);
    } else {
        setMessage(0x17a3, &info);
    }
    mIsHidden = false;
}

void RankingRuler::showScore(s32 score, f32 x) {
    nw4r::lyt::Pane* pane = getPaneByName("null_all");
    EGG::Vector2f position(x, 0.0f);
    pane->SetTranslate(EGG::Vector3f(position.x, position.y, 0.0f));
    Text::Info info;
    info.mIntToPass[0] = score;
    setMessage(0x13f1, &info);
    mIsHidden = false;
}

void RankingRuler::hide() {
    mIsHidden = true;
}

const char* RankingWindow::getTypeName() const {
    return "RankingWindow";
}

RankingWindow::RankingWindow() {}

RankingWindow::~RankingWindow() {}

void RankingWindow::load(s32 type) {
    ControlLoader loader(this);
    const char* animNames[] = {nullptr, nullptr};
    switch (type) {
    case TYPE_MYSELF_RANK_PUSH:
        loader.load("ranking", "RankingWindowMyselfTimeRankPush", "WindowMyself", animNames);
        break;
    case TYPE_MYSELF_RANK:
        loader.load("ranking", "RankingWindowMyselfTimeRank", "WindowMyself", animNames);
        break;
    case TYPE_NORMAL_RANK_PUSH:
        loader.load("ranking", "RankingWindowNormalTimeRankPush", "WindowNormal", animNames);
        break;
    case TYPE_NORMAL_RANK:
        loader.load("ranking", "RankingWindowNormalTimeRank", "WindowNormal", animNames);
        break;
    case TYPE_NORMAL_TIME_PUSH:
        loader.load("ranking", "RankingWindowNormalTimePush", "WindowNormal", animNames);
        break;
    case TYPE_NORMAL_PUSH:
        loader.load("ranking", "RankingWindowNormalPush", "WindowNormal", animNames);
        break;
    }
    mType = type;
    mDrawPriority = 20.0f;
}

void RankingWindow::initSelf() {
    mIsHidden = true;
}

void RankingWindow::onUpdate() {
    switch (mType) {
    case TYPE_NORMAL_TIME_PUSH:
    case TYPE_NORMAL_PUSH:
    case TYPE_MYSELF_RANK_PUSH:
    case TYPE_NORMAL_RANK_PUSH:
        if (!mIsHidden) {
            Text::Info info;
            info.mPlayerId[0] = 0;
            setTextBoxMessage("position", 0x17ac, &info);
        }
        break;
    }
}

void RankingWindow::hide() {
    mIsHidden = true;
}

static inline void scaleWidth(EGG::Vector2f& size, f32 scale) { size.x *= scale; }

void RankingWindow::show(const EGG::Vector2f& position, u32 nameMessage, u32 timeMessage, const Text::Info* info,
                         s32 rank) {
    mIsHidden = false;
    nw4r::lyt::Pane* pane = getPaneByName("Window_00");
    EGG::Vector2f offset(0.6f * pane->mSize.width, 0.6f * pane->mSize.height);
    scaleWidth(offset, SectionMgr::sInstance->mCurSection->mPointerScale.x);
    f32 right = sRankingSettings.mHalfWidth - 1.1f * pane->mSize.width;
    f32 left = 1.1f * pane->mSize.width + -sRankingSettings.mHalfWidth;
    EGG::Vector2f place;
    if (position.x < left || (position.x >= 0.0f && position.x < right)) {
        place.x = position.x + offset.x;
    } else {
        place.x = position.x - offset.x;
    }
    f32 top = sRankingSettings.mTop - 0.5f * pane->mSize.height;
    f32 bottom = 0.5f * pane->mSize.height;
    bottom += sRankingSettings.mBottom;
    f32 middle = (top + bottom) / 2.0f;
    if (position.y > middle) {
        place.y = position.y - offset.y;
        if (place.y < bottom) {
            place.y = bottom;
        }
    } else {
        place.y = position.y + offset.y;
        if (place.y > top) {
            place.y = top;
        }
    }
    nw4r::lyt::Pane* nullAll = getPaneByName("null_all");
    nullAll->SetTranslate(reinterpret_cast<const nw4r::math::VEC2&>(place));

    setTextBoxMessage("name", nameMessage, info);
    switch (mType) {
    case TYPE_MYSELF_RANK_PUSH:
    case TYPE_MYSELF_RANK:
    case TYPE_NORMAL_RANK_PUSH:
    case TYPE_NORMAL_RANK:
    case TYPE_NORMAL_TIME_PUSH:
        setTextBoxMessage("time", timeMessage, info);
        break;
    }
    switch (mType) {
    case TYPE_MYSELF_RANK_PUSH:
    case TYPE_MYSELF_RANK:
    case TYPE_NORMAL_RANK_PUSH:
    case TYPE_NORMAL_RANK:
        setTextBoxMessage("rank", 0x25e6);
        switch (rank) {
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            setTextBoxMessage("rank_icon", rank + 0xd2d);
            break;
        default:
            resetTextBoxMessage("rank_icon");
            break;
        }
        break;
    }
}

} // namespace UI
