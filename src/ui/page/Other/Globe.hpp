#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Other/Globe.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <system/Mii.hpp>
#include <ui/UITypes.hpp>
#include <ui/Page.hpp>
#include <ui/ctrl/UIControl.hpp>

extern "C" void* __vt__Q26System3Mii[];

namespace UI {
namespace Pages {

enum {
    MII_TYPE_NONE = 7,
};

// An empty Mii that a page holds. It points to the game's table of virtual functions; the constructor of Mii would put a
// second copy of the table into this file.
class StoredMii {
public:
    StoredMii() {
        mTable = __vt__Q26System3Mii;
        get().init(MII_TYPE_NONE);
    }
    Mii& get() { return *reinterpret_cast<Mii*>(this); }

private:
    void** mTable;
    u8 _04[sizeof(Mii) - 4];
};

class Globe : public Page { // ID 0x95
public:
    static const PageId id = PAGE_GLOBE;

    enum MessageType {
        MESSAGE_NORMAL = 0,
        MESSAGE_REGISTER_FRIEND = 1,
        MESSAGE_START = 2,
    };

    // The pictures of the window.
    enum Icon {
        ICON_OFFLINE = 0,
        ICON_ONLINE = 1,
        ICON_RANDOM_MATCHING = 2,
        ICON_FRIEND_PARENT = 3,
        ICON_COMMENT = 4,
        ICON_REGISTER_FRIEND = 5,
        ICON_CLOSE_MATCHING = 6,
    };

    // Every kind of target waits for the globe to arrive and then fills in the texts, once.
    enum State {
        STATE_SELF_MOVING = 0,
        STATE_SELF = 1,
        STATE_MII_MOVING = 2,
        STATE_MII = 3,
        STATE_FRIEND_MOVING = 4,
        STATE_FRIEND = 5,
        STATE_FRIEND_MOVING_QUIET = 6,
        STATE_FRIEND_QUIET = 7,
        STATE_FRIEND_CODE_MOVING = 8,
        STATE_FRIEND_CODE = 9,
        STATE_MESSAGE_MOVING = 10,
        STATE_MESSAGE = 11,
        STATE_VIEW_2 = 12,
        STATE_VIEW_1 = 13,
        STATE_VIEW_0 = 14,
        STATE_POSITION_6 = 15,
        STATE_POSITION_5 = 16,
    };

    class MessageWindow : public LayoutUIControl {
    public:
        ~MessageWindow() override {}
        void initSelf() override;
        NW4R_UT_RTTI_DECL(MessageWindow);
        const char* getTypeName() const override;

        void load(const char* folderName, const char* ctrName, const char* variant);
        void show(u32 bmgId, s32 icon, Mii* mii);
        void hide();
        bool isHidden() const;
    }; // 0x174

    // Told about the Mii as soon as it is shown.
    typedef PtmfHolderBase_1A<void, const Mii&> Handler;
    static_assert(sizeof(Handler) == 0x4);

    Globe();
    ~Globe() override;
    void onInit() override;
    void onActivate() override;
    void beforeEntranceAnimations() override;
    void beforeExitAnimations() override;
    void afterControlUpdate() override;
    NW4R_UT_RTTI_DECL(Globe);

    void showSelf(const Handler* onShown);
    void showMii(const Mii& mii, u16 longitude, u16 latitude, u32 location, bool isNear, const Handler* onShown);
    void showFriend(const Mii& mii, u32 friendIdx, const Handler* onShown);
    void setFriendActivityVisible(bool isVisible);
    void showFriendCode(u32 friendIdx);
    void setMessage(const Mii& mii, u16 longitude, u16 latitude, u32 location, u32 bmgId, u32 type, const Mii* sender,
        const Handler* onShown);
    void setView2();
    void setView1();
    void setView0();
    void setPosition6(u16 longitude, u16 latitude);
    void setPosition5(u16 longitude, u16 latitude);

    void clear();
    void setMiiName(Mii* mii);
    void setFriendCode(const u64& friendCode);
    void setCountry(u32 location);
    void setFlag(u32 location);
    void callHandler(const Mii& mii);
    static f32 toDegrees(s32 angle);
    static u32 getFriendActivityBmg(u32 status);

    ManipulatorManager mManipulatorManager; // 0x44
    MessageWindow mMessage;                 // 0x54
    LayoutUIControl mMiiName;               // 0x1c8
    s32 mState;                             // 0x33c
    StoredMii mMii;                          // 0x340
    u32 mFriendIdx;                         // 0x3f8
    s32 mFriendStatus;                      // 0x3fc
    u32 mBmgId;                             // 0x400
    u32 mLocation;                          // 0x404: country, region and city
    s32 mMessageType;                       // 0x408
    const Handler* mOnShown;                // 0x40c
    StoredMii mSender;                       // 0x410
}; // 0x4c8
static_assert(sizeof(Globe) == 0x4c8);

} // namespace Pages
} // namespace UI
