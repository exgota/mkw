#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Other/Ending.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>
#include <ui/ctrl/ModelControl.hpp>

namespace UI {

//_sinit_ at 805cd91c
class MiiNameMsgPrinter : public MessageGroup { //prints a message that contains the current mii name and/or the user friendcode
public:
    MiiNameMsgPrinter(); //805ee8d0
    ~MiiNameMsgPrinter(); //805ee900
    void load(); //805ee958
    void printMessage(u32 bmgId); //805eea78
    //bmgId is used to get the format, swprintf has args format (depends on bmgId), miiName, 4 digits of friend code, 4 digits of friend code, 4 digits of friend code
    //this can print "Congratulations, miiName, you've won" but also friend code related messages
    wchar_t mMiiName[11]; //0x14
    u8 unk_0x2a[0x30 - 0x2a]; //0x2a
    u64 mFriendCode; //0x30

    wchar_t mMessage[0x400]; //0x38 
}; //0x838

class StaffRollControl : public LayoutUIControl {
public:
    //no ctor
    ~StaffRollControl() override; //805cae24 vtable 808b8558
    void initSelf() override; //0x18 805caf30
    NW4R_UT_RTTI_DECL(StaffRollControl);
    const char* getTypeName() const override; //0x2c 805caddc
}; //0x174

class StaffRollText {
public:
    StaffRollText(); //805cb074
    ~StaffRollText(); //805cb0d0
    void load(const char* ctrName, const char* variant); //805cae7c inlined
    void appearAnimated();  //805caf68 slides from the outside inlined
    void disappearAnimated(); //805cafa0 slides to the outside inlined

    StaffRollControl mCategory;
    StaffRollControl mDeveloppers;
}; //0x2e8

class EndingMovieControl : public LayoutUIControl {
public:
    EndingMovieControl(); //805cbb0c
    ~EndingMovieControl() override; //805cbb48 vtable 808b84a0
    void initSelf() override; //0x18 805cbc98
    NW4R_UT_RTTI_DECL(EndingMovieControl);
    const char* getTypeName() const override; //0x2c 805cbafc
    void load(const char* variant); //805cbba0
    void fadeIn(); //805cbcd0
    void fadeOut(); //805cbd08
    bool isCurrentAnimation1Or2(); //805cbd40 idk
}; //0x174

namespace Pages {
class StaffRoll : public Page { //ID 0X3d
public:
    static const PageId id = PAGE_STAFF_ROLL;
    StaffRoll(); //805cafd8
    ~StaffRoll() override; //805cb144 vtable 808b84dc
    void onInit() override; //0x28 805cb1c4
    void onActivate() override; //0x30 805cb704
    void beforeEntranceAnimations() override; //0x38 805cb754
    void beforeExitAnimations() override; //0x40 805cb758
    void afterControlUpdate() override; //0x4c 805cb75c
    NW4R_UT_RTTI_DECL(StaffRoll);
    void onClick(); //805cbaf0
    void setHasNotStarted(); //805cbad8

    PtmfHolder_0A<StaffRoll, void> mOnClickHandler; //0x44
    PageManipulatorManager mManipulatorManager; //0x58
    StaffRollText mStaffRolls[3]; //0x19c center, top and bottom
    u32* mBmgIds; //a54
    u32 mRollCount; //a58
    u32 mMaxDuration; //0x5c
    u32 mCurRollId; //0xa60
    bool mIsRollHidden; //0xa64
    bool mEndStaffRoll; //0xa65 set by onClick
    bool mHasNotStarted; //0xa66 essentially checks if duration == 0
    u8 padding[1];
}; //a68
static_assert(sizeof(StaffRoll) == 0xa68);

class EndingMovie : public Page { //ID 0x3e
public:
    static const PageId id = PAGE_ENDING_MOVIE;
    EndingMovie(); //805cbd88
    ~EndingMovie() override; //805cbe24 vtable 808b8424
    void onInit() override; //0x28 805cbea4 
    void onActivate() override; //0x30 805cc0a8
    void afterEntranceAnimations() override; //0x3c 805cc1b8
    void afterControlUpdate() override; //0x4c 805cc1bc
    NW4R_UT_RTTI_DECL(EndingMovie);
    PtmfHolder_1A<Page, void, u32> mOnMoviePrepared; //0x44 805cc2ec no idea r4
    ManipulatorManager mManipulatorManager; //0x58
    EndingMovieControl mEndingMovieControls[2]; //0x68 top and bottom
    u32 unk_0x350; //0x350 if set to -1, it'll not transition between the two controls  
}; //0x354
static_assert(sizeof(EndingMovie) == 0x354);

//809c1874

class CreditsCongrats : public Page { //ID 0x3F
public:
    enum State {
        NOT_PREPARED = 0,
        PREPARED = 1,
        HAS_CLICKED = 2,
        IS_PUBLISHING = 3,
        DONE_PUBLISHING = 4,
        AFTER_PUBLISHED_MSG = 5,
        AFTER_DONT_POST_TOO_MANY_WARNING = 6,
        PUBLISH_ERROR = 7,
        DONE = 8
    };

    static const PageId id = PAGE_CONGRATS_AFTER_CREDITS;
    CreditsCongrats(); //805cc3b8
    ~CreditsCongrats() override; //805cc44c vtable 808b83b4
    void onInit() override; //0x28 805cc4fc
    void onActivate() override; //0x30 805cc6e8
    void afterControlUpdate() override; //0x4c 805cc864
    void onResume(); //0x54 805ccc04
    NW4R_UT_RTTI_DECL(CreditsCongrats);

    void publish(); //805cd1b8 inlined in OnResume
    void afterPublish(); //805cd2e8 inlined in OnResume
    void afterPublishMsg(); //805cd3e8 shows the "don't post too many" inlined in OnResume
    void afterDontPostTooMany(); //805cd4e8 inlined in OnResume shows "thanks for playing" 0x1e19 bmg id

    void onClick(u32 hudSlotId); //805cd1ac
    void handlePublishError(); //805cd5e8

    PtmfHolder_1A<CreditsCongrats, void, u32> mOnClickHandler; //0x44 805cd1ac
    PageManipulatorManager mManipulatorManager; //0x58
    LayoutUIControl mEndingCloseBG; //0x19c menuother/ending/ctrl/endingclosebg.brctr, tt_ending_bg.tpl

    u32 mState; //0x310
    bool mHasClickedCongrats; //0x314
    u8 padding[3];
    void* mAjpgCreationWorkBuffer; //0x318
    void* mNwc24RelatedBuffer; //0x31c size 0x2c4b8, nwc24::CHJumpObj at 0x2C260
    EGG::AJPGCreator* mMsgBoardImageCreator; //0x320
    void* mAjpg; //0x324
    u32 mAjpgSize; //0x328

    DriverModelControl mDriverModelControl; //0x32c mii in the center of the screen
    u8 unk_0x4b4[4];
    MiiNameMsgPrinter mMiiNameMsgPrinter; //0x4b8
}; //total size 0xcf0
static_assert(sizeof(CreditsCongrats) == 0xcf0);
}//namespace Pages

} // namespace UI
