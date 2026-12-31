#include <rk_types.h>

extern "C" {
extern void* spInstance__Q26System15ResourceManager;
void* getFile__Q26System15ResourceManagerFlPCcPUl(void*, s32, const char*, u32*);
void* EffectResource_construct(void*, void*, void*);
}

inline void* loadFile(s32 archive, const char* name) {
  return getFile__Q26System15ResourceManagerFlPCcPUl(spInstance__Q26System15ResourceManager, archive, name, 0);
}

namespace EGG {
class Effect {
public:
  Effect(const char* name, int arg);
  u8 _00[0x7C];
};
} // namespace EGG

namespace Effects {

class Resource {
public:
  virtual ~Resource();
  u8 _04[0x1C];
};

class Menus {
public:
  Menus();
  virtual ~Menus();
  EGG::Effect* getEffectByIdx(u32 idx);

  Resource* mRes;
  EGG::Effect* mEffects[4];
};

Menus::Menus() {
  void* breff = loadFile(2, "Effect/RKMenu.breff");
  void* breft = loadFile(2, "Effect/RKMenu.breft");
  void* res = ::operator new(0x20);
  if (res != 0) {
    res = EffectResource_construct(res, breff, breft);
  }
  mRes = (Resource*)res;

  mEffects[0] = new EGG::Effect("rk_cursor", 1);
  mEffects[1] = new EGG::Effect("rk_cursor", 1);
  mEffects[2] = new EGG::Effect("rk_cursor", 1);
  mEffects[3] = new EGG::Effect("rk_cursor", 1);
}

Menus::~Menus() {
  delete mRes;
}

EGG::Effect* Menus::getEffectByIdx(u32 idx) {
  return mEffects[idx];
}

} // namespace Effects
