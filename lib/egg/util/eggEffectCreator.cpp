#pragma explicit_zero_data on
extern "C" {
void __dt__Q23EGG6EffectFv();
void calc__Q23EGG6EffectFv();
void create__Q23EGG6EffectFv();
void Effect_fade();
void Effect_followFade();
void Effect_kill();
void Effect_setDisableCalc();
void Effect_setDisableDraw();
void Effect_setDisableCalcDraw();
void Effect_setLife();
void Effect_setEmitRatio();
void Effect_setEmitInterval();
void Effect_setEmitEmitDiv();
void Effect_setPowerRadiationDir();
void Effect_setPowerSpecDir();
void Effect_setPowerSpecDirAddBase();
void Effect_setSpecDir();
void Effect_setSpecDirAddBase();
void Effect_setVelocity();
void Effect_setColor();
void Effect_setParticleSize();
void Effect_setParticleScale();
void Effect_setExpParticleManagerRotate();
void Effect_setParticleRotate();
void Effect_setLocalScle();
void Effect_setDynamicsScale();
void Effect_setAnimStop();
void Effect_reset();
void setMtx__Q23EGG6EffectFRCQ23EGG9Matrix34f();
void setPos__Q23EGG6EffectFRCQ23EGG8Vector3f();
void setScale__Q23EGG6EffectFRCQ23EGG8Vector3f();
void setScale__Q23EGG6EffectFf();
void* lbl_802A2DC8[34] __attribute__((aligned(8))) = {0, 0, (void*)__dt__Q23EGG6EffectFv, (void*)create__Q23EGG6EffectFv, (void*)Effect_fade, (void*)Effect_followFade, (void*)Effect_kill, (void*)Effect_setDisableCalc, (void*)Effect_setDisableDraw, (void*)Effect_setDisableCalcDraw, (void*)Effect_setLife, (void*)Effect_setEmitRatio, (void*)Effect_setEmitInterval, (void*)Effect_setEmitEmitDiv, (void*)Effect_setPowerRadiationDir, (void*)Effect_setPowerSpecDir, (void*)Effect_setPowerSpecDirAddBase, (void*)Effect_setSpecDir, (void*)Effect_setSpecDirAddBase, (void*)Effect_setVelocity, (void*)Effect_setColor, (void*)Effect_setParticleSize, (void*)Effect_setParticleScale, (void*)Effect_setExpParticleManagerRotate, (void*)Effect_setParticleRotate, (void*)Effect_setLocalScle, (void*)Effect_setDynamicsScale, (void*)setScale__Q23EGG6EffectFf, (void*)setScale__Q23EGG6EffectFRCQ23EGG8Vector3f, (void*)setPos__Q23EGG6EffectFRCQ23EGG8Vector3f, (void*)setMtx__Q23EGG6EffectFRCQ23EGG9Matrix34f, (void*)Effect_setAnimStop, (void*)calc__Q23EGG6EffectFv, (void*)Effect_reset};
}
#pragma explicit_zero_data reset

#include <egg/core/eggDisposer.hpp>
#include <nw4r/ut/utList.hpp>
namespace nw4r {
namespace ef {

class DrawInfo;
class EffectProject;

struct ResEmitter {
  u8 _00[0x96];
  u8 mFlags[2];
};

struct ResEmitterRef {
  ResEmitterRef() {}
  ResEmitterRef(const ResEmitterRef& other) : mPtr(other.mPtr) {}

  ResEmitter* mPtr;
};

class Resource {
public:
  static Resource* GetInstance();
  ResEmitterRef FindEmitter(const char* name, EffectProject* project) const;
};

class Effect {
public:
  u8 _00[0x1c];
  virtual void vf08();
  virtual void vf0C();
  virtual void vf10();
  virtual void vf14();
  virtual void vf18(u32 arg);
};

struct EffectActivity {
  nw4r::ut::List list;
  u8 _0C[0x10];
};

class EffectSystem {
public:
  static EffectSystem* GetInstance();
  void RetireEmitterAll(u32 group);
  void RetireParticleAll(u32 group);
  void Draw(const DrawInfo& info, u32 group);
  Effect* CreateEffect(const char* name, u32 group, u16 calcRemain);

  u8 _00000[0xC018];
  EffectActivity* mActivities;
};

u16 UtlistToArray(const nw4r::ut::List* list, void** array, int maxCount);

} // namespace ef
} // namespace nw4r

namespace EGG {
class EffectCreator;
}

extern "C" {
extern void* lbl_80386E30;
void EffectManager_setCreator(void* manager, EGG::EffectCreator* creator, int idx);
void EffectManager_resetCreator(void* manager, int idx);
void EffectSystem_Calc(EGG::EffectCreator* creator, u32 group, u32 arg);
}

namespace EGG {

class EffectCreator : public Disposer {
public:
  inline EffectCreator(int idx) : mIndex(idx), mGroupBase(idx * 4) {
    if (lbl_80386E30 != nullptr) {
      EffectManager_setCreator(lbl_80386E30, this, idx);
    }
  }

  virtual ~EffectCreator();
  virtual void stopAllEffect();
  virtual void calcAll();
  virtual void calcGroup(u32 group);
  virtual void draw(const nw4r::ef::DrawInfo& info, u32 group);
  virtual nw4r::ef::Effect* createEffect(const char* name);

  int mIndex;      // 0x10
  u32 mGroupBase;  // 0x14
};

} // namespace EGG

#ifdef CONSOLE_PORT
inline void* operator new(size_t, void* p) { return p; }
#endif

extern "C" EGG::EffectCreator* EffectCreator_construct(void* mem, int idx) {
#ifdef CONSOLE_PORT
  return new (mem) EGG::EffectCreator(idx);
#else
  static_cast<EGG::EffectCreator*>(mem)->__ct(idx);
  return static_cast<EGG::EffectCreator*>(mem);
#endif
}

namespace EGG {

EffectCreator::~EffectCreator() {
  stopAllEffect();
  if (lbl_80386E30 != nullptr) {
    EffectManager_resetCreator(lbl_80386E30, mIndex);
  }
}

void EffectCreator::stopAllEffect() {
  nw4r::ef::EffectSystem* system = nw4r::ef::EffectSystem::GetInstance();
  for (int i = 0; i < 4; i++) {
    u32 group = mGroupBase | i;
    system->RetireEmitterAll(group);
    system->RetireParticleAll(group);
  }
}

void EffectCreator::calcAll() {
  nw4r::ef::EffectSystem::GetInstance();
  for (int i = 0; i < 4; i++) {
    EffectSystem_Calc(this, mGroupBase | i, 0);
  }
}

void EffectCreator::calcGroup(u32 group) {
  nw4r::ef::EffectSystem::GetInstance();
  EffectSystem_Calc(this, mGroupBase | group, 0);
}

void EffectCreator::draw(const nw4r::ef::DrawInfo& info, u32 group) {
  nw4r::ef::EffectSystem::GetInstance()->Draw(info, mGroupBase | group);
}

nw4r::ef::Effect* EffectCreator::createEffect(const char* name) {
  nw4r::ef::ResEmitterRef res =
      nw4r::ef::Resource::GetInstance()->FindEmitter(name, nullptr);
  u32 group = mGroupBase;
  u16 flags = (res.mPtr->mFlags[0] << 8) | res.mPtr->mFlags[1];
  if (flags & 0x8000) {
    if (flags & 1) {
      group |= 3;
    } else {
      group |= 2;
    }
  } else if (flags & 1) {
    group |= 1;
  }
  return nw4r::ef::EffectSystem::GetInstance()->CreateEffect(name, group, 0);
}

} // namespace EGG

extern "C" void EffectSystem_Calc(EGG::EffectCreator* creator, u32 group, u32 arg) {
  nw4r::ef::EffectSystem* system = nw4r::ef::EffectSystem::GetInstance();
  void* effects[1024];
  const nw4r::ut::List* list = &system->mActivities[group].list;
  u16 num = nw4r::ef::UtlistToArray(list, effects, list->count);
  for (u16 i = 0; i < num; i++) {
    static_cast<nw4r::ef::Effect*>(effects[i])->vf18(arg);
  }
}
