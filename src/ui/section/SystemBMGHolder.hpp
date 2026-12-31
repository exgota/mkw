#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Section/SystemBMGHolder.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/text/Text.hpp>

namespace UI {

//! The few messages that are built into the game, such as its name for the save banner.
class SystemBMGHolder {
public:
    enum MessageId {
        MESSAGE_GAME_NAME = 99991,
        MESSAGE_SAVE_TITLE = 99992,
        MESSAGE_SAVE_SUBTITLE = 99993,
        MESSAGE_CHANNEL_NAME = 99994
    };

    SystemBMGHolder(); //80637998
    ~SystemBMGHolder(); //806379c8
    //! Loads the messages for the language of the console.
    void init(); //80637a20
    const wchar_t* getMessage(u32 messageId); //80637a8c

private:
    MessageGroup mMessages;
};

} // namespace UI
