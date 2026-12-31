#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Other/FriendList.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>
#include <ui/ctrl/PushButton.hpp>
#include <ui/ctrl/Menu/CtrlMenuText.hpp>
#include <ui/ctrl/SheetSelect.hpp>
#include <ui/ctrl/MessageWindowControl.hpp>

namespace UI {

//_sinit_ at 805d7f40
class FriendButton : public PushButton {
public:
    FriendButton(); //805d380c
    ~FriendButton() override; //805d3850 vtable 808b8d04
    void initSelf() override; //0x18 805d3c54
    void onUpdate() override; //0x1c 805d3c58
    NW4R_UT_RTTI_DECL(FriendButton);
    const char* getTypeName() const override; //0x2c 805d3800
    void onSelect(u32 hudSlotId) override; //0x40 805d4028
    void onDeselect(u32 hudSlotId) override; //0x44 805d4120

    void load(u32 id, MiiGroup* miiGroup); //805d38a8 inlined
    void setMii(u32 friendIdx); //805d3980

    MiiGroup* mMiiGroup; //0x254
    u32 mFriendIdx; //0x258
    s32 mStatus; //0x25c 
    //0 = nothing?, 1 = added but no mii, 2 = disconnected, 3 = online, 4 = public, 5 = froomhost
    bool mIsSelected; //0x260
    u8 padding[3];
};
static_assert(sizeof(FriendButton) == 0x264);

class JoinFriendButton : public PushButton {
public:
    JoinFriendButton(); //805d5510 inlined
    ~JoinFriendButton() override; //805d554c vtable 808b8c0c
    void onUpdate() override; //0x1c 805d5818
    NW4R_UT_RTTI_DECL(JoinFriendButton);
    const char* getTypeName() const override; //0x2c 805d5500
    void setStatus(u32 status); //805d56ac
};
static_assert(sizeof(JoinFriendButton) == 0x254);

namespace Pages {
class FriendList : public Page { //ID 0x96
public:
    static const PageId id = PAGE_FRIEND_LIST;
    FriendList(); //805d41c8
    ~FriendList() override; //805d43a8 vtable 808b8c58
    PageId getNextPage() const override; //805d7dd0
    void onInit() override; //0x28 805d446c
    void onDispose() override; //0x2c 805d4830
    void onActivate() override; //0x30 805d4834
    void onDeactivate() override; //0x34 805d4b70
    void beforeEntranceAnimations() override; //0x38 805d4a54
    void beforeExitAnimations() override; //0x40 805d4b5c
    void afterControlUpdate() override; //0x4c 805d4c10
    NW4R_UT_RTTI_DECL(FriendList);

    void addNewFriend(u32 idx); //805d4c8c adds mii inlined
    void onFriendButtonClick(FriendButton& friendButton, u32 hudSlotId); //805d4d08
    void onBackButtonClick(CtrlMenuBackButton& backButton, u32 hudSlotId); //805d4e50
    void onRightArrowPress(SheetSelectControl& control, u32 hudSlotId); //805d4ee4
    void onLeftArrowPress(SheetSelectControl& control, u32 hudSlotId); //805d5014
    void onBackPress(u32 hudSlotId); //805d510c
    static int compareFriendIndexes(u32* idx1, u32* idx2); //805d518c for qsort
    static int friendStatusToValue(u32 friendStatus); //805d521c used as part of the comparison, friendStatus can be 0/1/-1
    void updatePageCounter(); //805d5330 inlined
    void updateMiiGroup(); //805d53f8  

    ControlsManipulatorManager mManipulatorManager; //0x44
    FriendButton mFriendButtons[5]; //0x268
    CtrlMenuPageTitleText mTitleText; //0xe5c
    CtrlMenuBackButton mBackButton; //0xfd0
    SheetSelectControl mArrows; //0x1234
    LayoutUIControl mPageCounter; //0x176c
    MiiGroup mMiiGroup; //0x18e0
    u32 mSortedFriendsIdx[30]; //0x1978
    u8 unk_0x19f0[0x4];
    s32 mCurPageIdx; //0x19f4
    u32 mUpdateFrequency; //0x19f8 every 300 frames, updates the list, which is useful for newly registered friends
    PageId mNextPage;
    PtmfHolder_2A<FriendList, void, FriendButton&, u32> mOnFriendButtonClickHandler;  //0x1a00 805d4d08
    PtmfHolder_2A<FriendList, void, CtrlMenuBackButton&, u32> mOnBackButtonClickHandler; //0x1a14 805d4e50
    PtmfHolder_2A<FriendList, void, SheetSelectControl&, u32> mOnRightArrowPressHandler; //0x1a28 805d4ee4
    PtmfHolder_2A<FriendList, void, SheetSelectControl&, u32> mOnLeftArrowPressHandler; //0x1a3c 805d5014
    PtmfHolder_1A<FriendList, void, u32> mOnBackPressHandler; //0x1a50 805d510
};
static_assert(sizeof(FriendList) == 0x1a64);

class FriendInfo : public Page { //ID 0x97
public:
    static const PageId id = PAGE_FRIEND_INFO;
    FriendInfo(); //805d585c
    ~FriendInfo() override; //805d5a14 vtable 808b8b90
    PageId getNextPage() const override; //805d7db0
    void onInit() override; //0x28 805d5af4
    void onActivate() override; //0x30 805d6000
    void afterControlUpdate() override; //0x4c 805d6128
    NW4R_UT_RTTI_DECL(FriendInfo);

    void playSound(u32 friendStatus); //805d6390
    void setInfoText(MiiGroup& miiGroup, u32 friendIdx); //805d6470
    void onJoinButtonClick(JoinFriendButton& joinButton, u32 hudSlotId);   //805d6678
    void onRemoveButtonClick(PushButton& removeButton, u32 hudSlotId);  //805d690c
    void onBackButtonClick(CtrlMenuBackButton& backButton, u32 hudSlotId);  //0805d6950 
    void onBackPress(u32 hudSlotId);   //805d6994

    PtmfHolder_2A<FriendInfo, void, JoinFriendButton&, u32> mOnJoinButtonClickHandler;  //0x44 805d6678
    PtmfHolder_2A<FriendInfo, void, PushButton&, u32> mOnRemoveButtonClick; //0x58 805d690c
    PtmfHolder_2A<FriendInfo, void, CtrlMenuBackButton&, u32> mOnBackButtonClickHandler; //0x6c 805d6950 
    PtmfHolder_1A<FriendInfo, void, u32> mOnBackPressHandler; //0x80 805d6994
    ControlsManipulatorManager mManipulatorManager; //0x94
    CtrlMenuPageTitleText mTitleText; //0x2b8
    JoinFriendButton mJoinButton; //0x42c
    PushButton mRemoveButton; //0x680
    CtrlMenuBackButton mBackButton; //0x8d4
    LayoutUIControl mControl1; //0xb38
    LayoutUIControl mControl2; //0xcac
    LayoutUIControl mControl3; //0xe20
    LayoutUIControl mControl4; //0xf94
    u32 mSelectedFriendIdx; //0x1108
    MiiGroup mMiiGroup; //0x110c
    Mii* mFriendMii; //0x11a4
    PageId mNextPage; //0x11a8
    s32 mIsFriend; //0x11ac returns value of IsFriend
};
static_assert(sizeof(FriendInfo) == 0x11b0);

class FriendRemove : public Page { //ID 0x98
public:
    static const PageId id = PAGE_FRIEND_REMOVE;
    FriendRemove(); //805d69ac
    ~FriendRemove() override; //805d6b04 vtable 808b8b14
    PageId getNextPage() const override; //805d7d9c
    void onInit() override; //0x28 805d6ba4
    void onActivate() override; //0x30 805d6d40
    void onDeactivate() override; //0x34 805d6e10
    void onResume() override; //0x54 805d6ec8
    NW4R_UT_RTTI_DECL(FriendRemove);

    void onRemoveButtonClick(PushButton& button, u32 hudSlotId);  //805d6f9c
    void onCancelAndBackButtonClick(PushButton& button, u32 hudSlotId);  //805d7190
    void onBackPress(u32 hudSlotId);   //805d71ec

    PtmfHolder_2A<FriendRemove, void, PushButton&, u32> mOnRemoveButtonClickHandler;  //0x44 805d6f9c
    PtmfHolder_2A<FriendRemove, void, PushButton&, u32> mOnCancelAndBackButtonClickHandler; //0x58 805d7190
    PtmfHolder_1A<FriendRemove, void, u32> mOnBackPressHandler; //0x6c 805d71ec
    ControlsManipulatorManager mManipulatorManager; //0x80
    CtrlMenuPageTitleText mTitleText; //0x2a4
    PushButton mRemoveButton; //0x418
    PushButton mCancelButton; //0x66c
    CtrlMenuBackButton mBackButton; //0x8c0
    PageId mNextPage; //0xb24
};
static_assert(sizeof(FriendRemove) == 0xb28);

class FriendRemoving : public Page { //ID 0x99, the wait after clicking remove friend code on the previous page
public:
    static const PageId id = PAGE_FRIEND_REMOVING;
    enum Status {
        FRIEND_REMOVE_IDLE = 0,
        FRIEND_REMOVE_STARTING = 1,
        FRIEND_REMOVE_WAITING = 2, //waiting for save license request
        FRIEND_REMOVE_REQUEST_COMPLETE = 3,
        FRIEND_REMOVE_DONE = 4
    };
    FriendRemoving(); //805d7204
    ~FriendRemoving() override; //805d7278 vtable 808b8ab0
    PageId getNextPage() const override; //805d7d88
    int isHomeMenuWorking() const override; //0x14 805d7d80
    void onInit() override; //0x28 805d7308
    void onActivate() override; //0x30 805d7404
    void beforeExitAnimations(); //0x40 805d74f4
    void afterControlUpdate(); //0x4c 805d7658
    NW4R_UT_RTTI_DECL(FriendRemoving);

    ManipulatorManager mManipulatorManager;
    CtrlMenuPageTitleText mTitleText;
    BusySymbol mBusySymbol;
    MessageWindowControl mMessageWindow;
    Status mRemoveStatus; //0x4b0
    u32 mRemovedIdx; //0x4b4
    bool mHasNewFriendChallenge[4]; //0x4b8
};
static_assert(sizeof(FriendRemoving) == 0x4bc);

}//namespace Pages

} // namespace UI
