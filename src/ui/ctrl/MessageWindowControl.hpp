#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Ctrl/MessageWindowControl.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/ctrl/UIControl.hpp>

namespace UI {

class MessageWindowControl : public LayoutUIControl {
public:
    MessageWindowControl(); //805f9700
    ~MessageWindowControl() override; //805f973c vtable 808b9ee0
    NW4R_UT_RTTI_DECL(MessageWindowControl);
    const char* getTypeName() const override; //0x2c 805f96f4
    void load(const char* folderName, const char* ctrName, const char* variant); //805f9794
}; //total size 0x174

class MessageWindowControlScaleFade : public MessageWindowControl {
public:
    MessageWindowControlScaleFade(); //805f9820
    ~MessageWindowControlScaleFade() override; //805f985c vtable 808b9ea4
    void setPositionAnim(Element& positionAndScale, f32 curFrame) override; //805f98b8 0x20
    NW4R_UT_RTTI_DECL(MessageWindowControlScaleFade);
    const char* getTypeName() const override; //0x2c 805f9810
}; //total size 0x174

class SimpleMessageWindowControl : public LayoutUIControl {
public:
    SimpleMessageWindowControl(); //805f9900
    ~SimpleMessageWindowControl() override; //805f993c virtual 808b9e68
    void initSelf() override; //0x18 805f9a48
    NW4R_UT_RTTI_DECL(SimpleMessageWindowControl);
    const char* getTypeName() const override; //0x2c 805f98f0
    void load(const char* folderName, const char* ctrName, const char* variant); //805f9994
}; //total size 0x174

class BlackBackControlForMessage : public LayoutUIControl {
public:
    BlackBackControlForMessage(); //805f9abc
    ~BlackBackControlForMessage() override; //805f9af8 vtable 808b9e2c
    void setPositionAnim(Element& positionAndScale, f32 curFrame) override; //805f9bc4
    NW4R_UT_RTTI_DECL(BlackBackControlForMessage);
    const char* getTypeName() const override; //0x2c 805f9aac
    void load(const char* folderName, const char* ctrName, const char* variant); //805f9b50
}; //total size 0x174

class BusySymbol : public LayoutUIControl {
public:
    BusySymbol(); //805f9c34
    ~BusySymbol() override; //805f9c70 vtable 808b9df0
    void initSelf() override; //805f9d5c 0x18
    void onUpdate() override; //805f9df4 0x1c
    void setPositionAnim(Element& positionAndScale, f32 curFrame) override; //805f9d94
    NW4R_UT_RTTI_DECL(BusySymbol);
    const char* getTypeName() const override; //0x2c 805f9c24
    void load(const char* folderName, const char* ctrName, const char* variant); //805f9cc8
}; //total size 0x174

} // namespace UI
