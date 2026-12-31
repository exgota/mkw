#pragma once

#include "AIInfo.hpp"

namespace Enemy {

    class AIProbabilityBase {
        public:
            inline AIProbabilityBase() {
                mGroupKind = 0;
                mStartBoostLevel = 0;
            }

            virtual ~AIProbabilityBase() {}
            virtual void determineIfCanMiniturbo() {}
            virtual void getStartBoost() {}
            virtual void setDoTrick(bool) {}
            virtual s32 getStartBoostLevel() { return mStartBoostLevel; }
            virtual bool getDrift(bool) { return true; }
            virtual bool getMiniturbo() { return false; }
            virtual bool getTrick() { return false; }
            virtual bool getWheelie() { return false; }
            virtual bool vf_0x2C() { return false; }
            virtual bool isLaunchBlockLine() { return false; }

        protected:
            s32 mGroupKind;
            s32 mStartBoostLevel;
    };

    class AIProbabilityRace: public AIProbabilityBase {
        public:
            AIProbabilityRace();
            ~AIProbabilityRace();
            void determineIfCanMiniturbo();
            void getStartBoost();
            bool getDrift(bool);
            bool getMiniturbo();
            bool getTrick();
            bool getWheelie();
            bool vf_0x2C();
            bool isLaunchBlockLine();

        private:
            AIInfo* mpInfo;
            s32 field_0x10;
            bool mbCanDrift;
            bool mbCanMiniturbo;
    };

    class AIProbabilityBattle: public AIProbabilityBase {
        public:
            inline AIProbabilityBattle() { mbDoTrick = true; }
            ~AIProbabilityBattle() {}
            void determineIfCanMiniturbo() {}
            void setDoTrick(bool doTrick) { mbDoTrick = doTrick; }
            bool getDrift(bool) { return true; }
            bool getMiniturbo() { return false; }
            bool getTrick() { return mbDoTrick; }
            bool getWheelie() { return true; }
            bool vf_0x2C() { return false; }
            bool isLaunchBlockLine() { return false; }

        private:
            bool mbDoTrick;
    };

    class AIProbabilityDemo: public AIProbabilityBase {
        public:
            inline AIProbabilityDemo() {}
            ~AIProbabilityDemo() {}
            void determineIfCanMiniturbo() {}
            s32 getStartBoostLevel() { return 0; }
            bool getDrift(bool) { return true; }
            bool getMiniturbo() { return true; }
            bool getTrick() { return true; }
            bool getWheelie() { return true; }
            bool vf_0x2C() { return false; }
            bool isLaunchBlockLine() { return true; }
    };

}
