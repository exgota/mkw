#pragma once

#include "AIInfo.hpp"
#include "AIRank.hpp"
#include "AISpeed.hpp"
#include <egg/core/eggDisposer.hpp>
#include <rk_common.h>

namespace Enemy {

    // The part of the enemy parameters that other files use.
    struct AIParams {
        virtual ~AIParams();

        void* mpSpeedParams;
        void* mpActionParams;
        s32 mOpponentType;  // Which opponent a competition has
    };

    struct AIBattleTeams;
    struct AIObstacleSearches;

    class AIManagerEx {
        public:
            virtual ~AIManagerEx();
    };

    class AIManager: public AIManagerEx, public EGG::Disposer {
        public:
            static AIManager* createInstance();
            static void destroyInstance();
            static inline AIManager* getInstance() { return spInstance; }
            u32 getRandU32(u32);
            f32 getRandF32(f32);
            inline AIRankManager* getRankManager() { return mpRankManager; }
            inline AIParams* getParams() { return mpParams; }
            inline AIBattleTeams* getBattleTeams() { return mpBattleTeams; }
            inline AIObstacleSearches* getObstacleSearches() { return mpObstacleSearches; }
            inline s32 getPlayerCount() { return mPlayerCount; }

        private:
            AIManager();
            virtual ~AIManager();

            static AIManager* spInstance;

            s32 mPlayerCount;
            s32 mEngineClass;
            s32 mCpuMode;
            bool mbIsTimeTrials;
            AI* mpCpuPlayers[MAX_PLAYER_COUNT];
            AI* mpRealPlayers[MAX_PLAYER_COUNT];
            AIRankManager* mpRankManager;
            void* mpPathManager;
            AIParams* mpParams;
            AIObstacleSearches* mpObstacleSearches;
            AIBattleTeams* mpBattleTeams;   // Only exists in battles
    };

}
