#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Other/Notices.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>
#include <ui/ctrl/UIControl.hpp>

namespace UI {

//_sinit_ at 8063797c
namespace Pages {


class ESRBNotice : public Page { //ID 0x1 
public:
    static const PageId id = PAGE_ESRB_NOTICE;
    ESRBNotice(); //80637514
    ~ESRBNotice() override; //80637560 vtable 808bea54
    void onInit() override; //0x28 806375d4
    void afterControlUpdate() override; //0x4c 890637678
    NW4R_UT_RTTI_DECL(ESRBNotice);
    int isHomeMenuWorking() const override { return 2; } //0x14 80637968

    ManipulatorManager mManipulatorManager; //0x44
    LayoutUIControl mEsrbNoticeControl; //0x54
};
static_assert(sizeof(ESRBNotice) == 0x1c8);

}//namespace Pages

} // namespace UI
