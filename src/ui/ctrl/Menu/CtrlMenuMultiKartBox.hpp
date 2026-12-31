#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Menu/MultiKartSelect.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <stdio.h>
#include <ui/ctrl/UIControl.hpp>
#include <ui/layout/ControlLoader.hpp>

namespace UI {

class MultiKartBox : public LayoutUIControl { //doesn't seem to have any discerneable different
public:
    MultiKartBox() {} //8062b828
    ~MultiKartBox() override {} //8062b864 vtable 808bd270

    //! Loads the box of a player; with three or four players the boxes are smaller.
    void load(s32 playerCount, s32 hudSlotId) {
        const char* ctrName = getPosition(playerCount, hudSlotId) < 2 ? "MultiNULL2S" : "MultiNULL4S";
        char variant[8];
        snprintf(variant, 4, "%dP",
                 (getPosition(playerCount, hudSlotId) < 2 ? getPosition(playerCount, hudSlotId)
                                                          : getPosition(playerCount, hudSlotId) - 2) + 1);
        ControlLoader loader(this);
        loader.load("control", ctrName, variant, nullptr);
    }

private:
    //! The first two positions are those of the layout for two players.
    static s32 getPosition(s32 playerCount, s32 hudSlotId) {
        return playerCount <= 2 ? hudSlotId : hudSlotId + 2;
    }
};

} // namespace UI
