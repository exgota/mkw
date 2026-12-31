#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Ctrl/UIControl.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/UIControl.hpp>
#include <ui/layout/Layout.hpp>
#include <ui/ControlGroup.hpp>
#include <ui/layout/ControlLoader.hpp>
#include <ui/ctrl/Animation.hpp>

namespace UI {

//_sinit_ at 8063e930
class LayoutUIControl : public UIControl {
public:
    LayoutUIControl(); //8063d798
    void init() override; //0xc 8063dac0
    void update() override; //0x10 8063db00
    void draw(int drawPass) override; //0x14 8063dd84
    NW4R_UT_RTTI_DECL(LayoutUIControl);
    const char* getTypeName() const override; //0x2c 8063d788
    ~LayoutUIControl() override; //8063d8c0 vtable 808befb4
    void vf30() override; //0x30 8063e61c
    virtual void loadLayout(const char* folderName, const char* lytName); //0x38 8063d954 unused

    void loadPictureLayout(const char* folderName, const char* lytName); //8063d9c0
    void resetTextBoxMessage(const char* textBoxName); //8063deec
    void resetMsg(); //8063dfc8

    void setMessage(u32 bmgId, const Text::Info* text = nullptr); //8063ddb4
    nw4r::lyt::Pane* getPaneByName(const char* paneName) { return mLayout.getPaneByName(paneName); }
    void setTextBoxMessage(const char* textBoxName, u32 bmgId, const Text::Info* text = nullptr); //8063dcbc
    void setRootPane(const char* paneName); //8063da00
    void setPicturePane(const char* mainPane, const char* picturePane);
    void setPaneVisibility(const char* paneName, bool isVisible); //8063e54c
    void setMiiPane(const char* pane, const MiiGroup& miiGroup, u32 miiIdx, u32 textureIdx); //8063e3dc
    bool picturePaneExists(const char* paneName); //8063e328
    void cropMovie(const char* paneName, const nw4r::ut::Rect& rect); //8063e58c
    void cropMovie(const char* paneName, f32 left, f32 top, f32 right, f32 bottom); //8063e5c0

    UIAnimator mAnimator; //0x98
    MainLayout mLayout; //0xA8
    MessageGroup mCurFileBmgs; //0x144
    MessageGroup mCommonBmgs; //0x158
    PictureLayout* mPictureLayout; //0x16c
    nw4r::lyt::Pane* mRootPane;

    class MessageRequester : public PaneAction {
public:
        MessageRequester(LayoutUIControl* control, u32 bmgId, const Text::Info* info)
            : mControl(control), mBmgId(bmgId), mInfo(info) {}
        void operator()(nw4r::lyt::Pane* pane) override; //8063ddf4 808beffc
        LayoutUIControl* mControl; //0x4
        u32 mBmgId; //0x8
        const Text::Info* mInfo; //0xc
    }; //total size 0xc

    class MessageResetter : public PaneAction {
public:
        MessageResetter(LayoutUIControl* control) : mControl(control) {}
        void operator()(nw4r::lyt::Pane* pane) override; //8063e000 vtable 808beff0
        LayoutUIControl* mControl;
    };

};//Total Size 0x174
static_assert(sizeof(LayoutUIControl) == 0x174);

class LayoutUIControlScaleFade : public LayoutUIControl {
public:
    LayoutUIControlScaleFade(); //8063e674
    ~LayoutUIControlScaleFade() override; //8063e7a8 vtable 808bef78
    void setPositionAnim(Element& positionAndScale, f32 curFrame) override; //0x20 8063e840 
    NW4R_UT_RTTI_DECL(LayoutUIControlScaleFade);
    const char* getTypeName() const override; //0x2c 8063e664
};

//total size 0xC

} // namespace UI
