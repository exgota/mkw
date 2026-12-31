#pragma once

#include "system/CourseMap.hpp"
#include "util/State.hpp"

namespace System {
    struct KPadRaceInputState;
}

namespace Enemy {

    struct AI;
    struct AIInfo;
    struct AIControlBase;
    struct AISpeedBase;
    struct AIItemBase;
    struct AILookAt;
    struct AITrickHandler;

    // All sequencers of the enemies share the code of this one.
    struct AIEngine: public Util::StateSequencer<AIControlBase> {
        AIEngine(const AI&);
        virtual ~AIEngine();
        virtual void init();
        virtual void update(const System::MapdataEnemyPathAccessor*);
        virtual void onOutOfBounds(const System::MapdataJugemPoint&);
        virtual void stateInitReady();
        virtual void stateReady();
        virtual void stateInitRunCPU();
        virtual void stateRunCPU();
        virtual void stateInitRunHuman();
        virtual void stateRunHuman();
        virtual void stateInitGhostIdle();
        virtual void stateGhostIdle();
        virtual void stateInitAfterGoal();
        virtual void stateAfterGoal();
        virtual void stateInitStop();
        virtual void stateStop();
        void endRace();
        void forceRecalculation(bool);
        void resetInput();
        void applyInput();
        void updateForceRecalculation();
        void stateExitAfterGoal();
        void setNextState(Util::State<AIEngine>* state) {
            Util::StateSequencer<AIControlBase>::setNextState(reinterpret_cast<Util::State<AIControlBase>*>(state));
        }

        Util::State<AIEngine> mStateReady;
        Util::State<AIEngine> mStateRunCPU;
        Util::State<AIEngine> mStateRunHuman;
        Util::State<AIEngine> mStateGhostIdle;
        Util::State<AIEngine> mStateAfterGoal;  // The racer will keep moving on goal
        Util::State<AIEngine> mStateStop;       // Used in Battles and Tournaments. The racer will stop moving on goal
        AIInfo* mpInfo;
        AIControlBase* mpControl;
        AISpeedBase* mpSpeed;
        AIItemBase* mpItem;
        System::KPadRaceInputState* mInput;
        AITrickHandler* mpTrickHandler;
        AILookAt* mpLookAt;
        s32 field_0x15C;
        bool mbForceRecalculation;
        bool mbForcingRecalculation;
        bool mbDisableForceRecalculation;
        bool mbMatchEnded;
    };

    struct AIEngineKart: public AIEngine {
        AIEngineKart(const AI&);
        ~AIEngineKart();
        void init();
        void update(const System::MapdataEnemyPathAccessor*);
        void onOutOfBounds(const System::MapdataJugemPoint&);
        void stateInitRunCPU();
        void stateRunCPU();
    };

    struct AIEngineBike: public AIEngine {
        AIEngineBike(const AI&);
        ~AIEngineBike();
        void init();
        void update(const System::MapdataEnemyPathAccessor*);
        void onOutOfBounds(const System::MapdataJugemPoint&);
        void stateInitRunCPU();
        void stateRunCPU();
    };

} // namespace Enemy
