#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Ctrl/CtrlRace/CtrlRaceBalloon.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <egg/math/eggVector.hpp>
#include <system/RaceConfig.hpp>
#include <ui/UITypes.hpp>
#include <ui/ctrl/UIControl.hpp>

namespace Item {
class ItemObj;
}
namespace Kart {
class KartObject;
}

namespace UI {

class CtrlRaceNameBalloon;
class CtrlRaceItemBalloon;

//! Decides which players and items get a balloon on one screen
class RaceBalloons {
public:
    enum { MAX_NAMES = 3 };

    RaceBalloons(); //807f1c58
    ~RaceBalloons(); //80858864
    void update(); //807f132c
    s32 takeNewPlayer(); //807f1b8c a player that waits for a balloon, or -1
    s32 findPlayer(s32 playerId) const; //807f1bf0 the slot that shows this player, or -1
    void addNameBalloon(CtrlRaceNameBalloon* balloon); //807f1c34
    void addItemBalloon(CtrlRaceItemBalloon* balloon); //807f1c50
    void init(u8 hudSlotId); //807f1d44
    const EGG::Vector3f& getPosition(u8 playerId) const; //807f1da4
    void onItemObjTargeting(Item::ItemObj* item); //807f1db4
    void resetItems(); //807f1f24

    s8 getPlayerId() const { return System::RaceConfig::spInstance->getHudPlayerId(mHudSlotId); }
    void clearSlot(s32 slot) {
        mPlayerIds[slot] = -1;
        mIsShown[slot] = false;
    }
    Item::ItemObj* getItem() const { return mTargetingItem != nullptr ? mTargetingItem : mClosestItem; }

    bool mIsShown[MAX_NAMES]; //0x0
    u8 mHudSlotId; //0x3
    s32 mNameCount; //0x4
    CtrlRaceNameBalloon* mNameBalloons[MAX_NAMES]; //0x8
    s32 mPlayerIds[MAX_NAMES]; //0x14 -1 for a free slot
    EGG::Vector3f mPositions[12]; //0x20 of each player, relative to the camera
    s32 mDangerousPlayerId; //0xb0 the closest player behind with a star or the like
    f32 mItemDistance; //0xb4 squared
    Item::ItemObj* mClosestItem; //0xb8
    Item::ItemObj* mTargetingItem; //0xbc a shell that chases this screen's player
    CtrlRaceItemBalloon* mItemBalloon; //0xc0
};
static_assert(sizeof(RaceBalloons) == 0xc4);

//! Name tag above another player
class CtrlRaceNameBalloon : public LayoutUIControl {
public:
    CtrlRaceNameBalloon(); //808588cc
    void initSelf() override; //0x18 807efec8
    void onUpdate() override; //0x1c 807f06e8
    NW4R_UT_RTTI_DECL(CtrlRaceNameBalloon);
    ~CtrlRaceNameBalloon() override {} //807f4820
    const char* getTypeName() const override; //0x2c 807efd0c

    void load(u8 hudCount, u8 hudSlotId, RaceBalloons* balloons); //807efd18
    void updateInfo(u8 playerId); //807f0044
    void fadeOut(); //807f0d30
    void hide(); //807f0ed4
    void fadeIn(); //807f0f98
    void updatePosition(u8 playerId); //807f1094

    void playAnimation(u32 groupId, u32 animation) {
        mAnimator.getAnimationGroupById(groupId).playAnimationAtFrame(animation, 0.0f);
    }
    void releasePlayer() {
        if (mBalloons != nullptr && mPlayerId >= 0) {
            s32 slot = mBalloons->findPlayer(mPlayerId);
            if (slot >= 0 && RaceBalloons::MAX_NAMES > slot) {
                mPlayerId = -1;
                mBalloons->mIsShown[slot] = false;
            }
        }
    }

    bool mIsOnline; //0x174
    u8 mHudSlotId; //0x175
    u8 mHudCount; //0x176
    s32 mPlayerId; //0x178 whose name this is
    RaceBalloons* mBalloons; //0x17c
    nw4r::lyt::Pane* mPane; //0x180
    nw4r::lyt::Pane* mLine; //0x184
};
static_assert(sizeof(CtrlRaceNameBalloon) == 0x188);

//! Warning about an item or a dangerous player from behind
class CtrlRaceItemBalloon : public LayoutUIControl {
public:
    CtrlRaceItemBalloon(); //8085891c
    void initSelf() override; //0x18 807f2118
    void onUpdate() override; //0x1c 807f22bc
    NW4R_UT_RTTI_DECL(CtrlRaceItemBalloon);
    ~CtrlRaceItemBalloon() override {} //807f47bc
    const char* getTypeName() const override; //0x2c 807f1f40

    void load(u8 hudCount, u8 hudSlotId, RaceBalloons* balloons); //807f1f50
    void updateItemIcon(Item::ItemObj* item); //807f2b74
    void updateItemPosition(Item::ItemObj* item); //807f2c84
    void updatePlayerIcon(Kart::KartObject* kart, u8 playerId); //807f34ec
    void updatePlayerPosition(u8 playerId); //807f368c
    void updateBossPosition(); //807f3d68
    void fadeOut(); //807f4550
    void hide(); //807f4680
    void fadeIn(); //807f46c0

    void playAnimation(u32 groupId, u32 animation) {
        mAnimator.getAnimationGroupById(groupId).playAnimationAtFrame(animation, 0.0f);
    }

    bool mIsOnline; //0x174
    u8 mHudSlotId; //0x175
    u8 mHudCount; //0x176
    s32 mPlayerId; //0x178
    s32 mPlayerState; //0x17c what the icon shows for a player
    s32 mItemObjId; //0x180 what the icon shows for an item
    f32 mLastX; //0x184
    RaceBalloons* mBalloons; //0x188
    Item::ItemObj* mItem; //0x18c
    nw4r::lyt::Pane* mPane; //0x190
    bool mHasBoss; //0x194
};
static_assert(sizeof(CtrlRaceItemBalloon) == 0x198);

} // namespace UI
