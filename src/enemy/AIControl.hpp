#pragma once

#include "AIRank.hpp"
#include "AIPath.hpp"
#include "system/CourseMap.hpp"
#include "util/State.hpp"

namespace Enemy {

    struct AIBlockLine;
    class AIProbabilityBase;

    // This struct tracks the current airtime of a CPU
    // and it also starts a small countdown everytime the CPU
    // lands on the ground after being airborne for 20 frames.
    // While this runs in the background during matches, the game
    // doesn't seem to use it for anything.
    struct AIAirtimeTracker {
        inline AIAirtimeTracker(const AIInfo&);
        virtual ~AIAirtimeTracker();
        virtual void init(s32);
        virtual void update();
        bool isCurrentGroundStartTimerZero();

        AIInfo* mpInfo;
        s32 mInitialGroundStartTimer;   // Initial countdown time set when landing.
        s32 mAirtime;
        s32 mCurrentGroundStartTimer;   // Current countdown time.
    };

    // This struct manages the probability of a CPU avoiding the POW block,
    // and is also in charge of avoiding it when said probability passes.
    struct AIPowAvoider {
        inline AIPowAvoider(const AIInfo&);
        virtual ~AIPowAvoider();
        virtual void init();
        virtual void update();
        inline bool isSameTeam(s32);

        AIInfo* mpInfo;
        s32 mAvoidChance;   // How likely the CPU is going to avoid the POW block.
    };

    struct AIControlBase: public Util::StateSequencer<AIControlBase> {
        AIControlBase(const AIInfo&);
        virtual ~AIControlBase();
        virtual void init();
        virtual void update();
        virtual void onRaceStart();
        virtual void initAfterManager();
        virtual void setStartDashTypeToKart();
        virtual void onOutOfBoundsInner(const System::MapdataJugemPoint&);
        virtual void onForceRecalculation(const EGG::Vector3f&);
        virtual void onPlayerGoal();
        virtual void onCpuGoal();
        virtual AIRank* getAIRank();
        virtual void* getAIBlockLine();
        virtual AIProbabilityBase* getAIProbability() { return mpProbability; }
        virtual EGG::Vector3f vf_0x48();
        virtual void setBattleType(s32) {}
        virtual void setAIRankTopOfPlayer(AIRank*);
        virtual void setDoNotSelectBackward(bool) {}
        virtual bool isAllStopAfterGoal();
        virtual void doUpdate_(const DriveInfo&);
        virtual void setBasicDriveInfo_(DriveInfo&);

        AIInfo* mpInfo;
        AIPathHandler* mpPathHandler;
        void* mpStuck;
        AIProbabilityBase* mpProbability;
        void* mpAutoSteer;
        void* mpDriftDrive;
        DriveInfo* mpDriveInfo;
        AIAirtimeTracker* mpAirtimeTracker;
        AIPowAvoider* mpPowAvoider;
        s32 field_0x5C;
    };

    // Drives in races. The battle and competition classes build on it.
    struct AIControlRace: public AIControlBase {
        AIControlRace(const AIInfo&);
        ~AIControlRace();
        void init();
        void update();
        void initAfterManager();
        void onOutOfBoundsInner(const System::MapdataJugemPoint&);
        AIRank* getAIRank() { return mpRank; }
        void* getAIBlockLine() { return mpBlockLine; }
        void setAIRankTopOfPlayer(AIRank* rank) { mpRankTopOfPlayer = rank; }
        void doUpdate_(const DriveInfo&);
        virtual void stateInitRun();
        virtual void stateRun();
        void setCpuModeArg(AIPathHandler::InitArg&);

        Util::State<AIControlRace> mStateRun;
        AIRank* mpRank;
        AIRank* mpRankTopOfPlayer;
        AIBlockLine* mpBlockLine;
    };

    struct AIControlDemo: public AIControlBase {
        AIControlDemo(const AIInfo&);
        ~AIControlDemo();
        void init();
        void update();
        void initAfterManager();
        virtual void stateInitStart();
        virtual void stateStart();
        virtual void stateInitRun();
        virtual void stateRun();
        virtual void stateInitEnd();
        virtual void stateEnd();

        Util::State<AIControlDemo> mStateInit;
        Util::State<AIControlDemo> mStateRun;
        Util::State<AIControlDemo> mStateEnd;
        s32 mTimeUntilStateRun;
    };

}
