#include <egg/core/eggDisposer.hpp>
#include <rk_types.h>
#include <util/Random.hpp>

namespace Audio {

class RandomMgr : public Util::Random {
public:
  RandomMgr() {}
  virtual ~RandomMgr();

  static void destroyInstance();

  EGG::TDisposer<RandomMgr> mDisposer; // 0x18
};

} // namespace Audio

extern "C" Audio::RandomMgr* lbl_1_bss_7058;

template class EGG::TDisposer<Audio::RandomMgr>;

extern "C" Audio::RandomMgr* AudioRandomMgr_createInstance() {
  if (!lbl_1_bss_7058) {
    lbl_1_bss_7058 = new Audio::RandomMgr();
  }
  return lbl_1_bss_7058;
}

namespace Audio {

void RandomMgr::destroyInstance() {
  if (lbl_1_bss_7058) {
    RandomMgr* instance = lbl_1_bss_7058;
    lbl_1_bss_7058 = nullptr;
    delete instance;
  }
}

RandomMgr::~RandomMgr() {}

} // namespace Audio

extern "C" {

int AudioRandomMgr_randInt(Audio::RandomMgr* self, int low, int high) {
    return low + self->nextU32(high - low);
}

float AudioRandomMgr_randFloat(Audio::RandomMgr* self, float low, float high) {
    float range = high - low;
    return low + self->nextF32(range);
}

bool fn_1_356C0C(Audio::RandomMgr* self, int chance) {
    if (chance >= 100)
        return true;
    if (chance <= 0)
        return false;
    return self->nextU32(100) < chance;
}

bool fn_1_356C6C(Audio::RandomMgr* self, int total, int amount) {
    if (total) {
        int totalSign, amountSign;
        amountSign = amount >> 31;
        totalSign = total >> 31;
        int numerator = (amountSign ^ amount) - amountSign;
        int denominator = (totalSign ^ total) - totalSign;
        if (numerator >= denominator)
            return true;
        if (self->nextU32(denominator) < numerator)
            return true;
    }
    return false;
}

} // extern "C"
