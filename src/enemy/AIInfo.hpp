#pragma once

#include "AIPath.hpp"
#include "system/KPadController.hpp"

namespace Enemy {

    struct AI;

    struct AIInfo {
        AIInfo();
        ~AIInfo() {}
        void reset();
        void setAction(u16);
        void resetAction(u16);
        void setStickX(f32);

        AI* mpAI;
        System::KPadRaceInputState* mpInput;
        AIPathHandler* mpPathHandler;
        u16 mActions;
        f32 mStickX;
    };

}
