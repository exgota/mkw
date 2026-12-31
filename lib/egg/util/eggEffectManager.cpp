// Effect manager of EGG: a table of effect creators on top of nw4r::ef.
#include <string.h>

#include <nw4r/ut/utList.hpp>

namespace EGG {
class Heap;
}

namespace nw4r {
namespace math {
struct VEC3;
struct MTX34;
} // namespace math

namespace ef {

class MemoryManagerBase {
public:
    virtual void vf08();
    virtual void GarbageCollection();
};

class EffectSystem {
public:
    static EffectSystem* GetInstance();
    void RetireEmitterAll(u32 group);
    void RetireParticleAll(u32 group);
    void SetProcessCamera(const math::VEC3& pos, const math::MTX34& view, f32 near, f32 far);

    MemoryManagerBase* mMemoryManager;
    u8 _04[0xC060];
    u8 mIsEnabled;

    void enable() { mIsEnabled = 1; }
};

} // namespace ef
} // namespace nw4r

class EffectCreatorBase {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void calc();
    virtual void vf14();
    virtual void draw(void* drawInfo, u32 arg);
    virtual void create(void* info);
};

struct EffectManagerData {
    u32 mGroupNum;
    int mCreatorNum;
    char mName[0x20];
    EffectCreatorBase** mCreators;
    u32 _2C;
};

struct EffectObject {
    u8 _00[8];
    u32 mId;
};

#pragma explicit_zero_data on
extern "C" {
void* MemoryManagerBase_destroy(void* self, int flag);
void* lbl_802A2F08[26] = {0, 0, (void*)MemoryManagerBase_destroy};
extern char lbl_802576B8[];
}
#pragma explicit_zero_data reset

void* operator new[](size_t size, EGG::Heap* heap, int align);

extern "C" void fn_8022500C(void** self) {
    *self = lbl_802A2F08;
}

extern "C" void EffectManager_setCreator(EffectManagerData* self, EffectCreatorBase* creator, int idx) {
    self->mCreators[idx] = creator;
}

extern "C" void EffectManager_resetCreator(EffectManagerData* self, int idx) {
    self->mCreators[idx] = NULL;
}

extern "C" void EffectManager_resetAllCreator(EffectManagerData* self) {
    for (int i = 0; i < self->mCreatorNum; i++) {
        self->mCreators[i] = NULL;
    }
}

extern "C" void EffectManager_stopAllEffect(EffectManagerData* self) {
    nw4r::ef::EffectSystem* system = nw4r::ef::EffectSystem::GetInstance();
    for (u32 i = 0; i < self->mGroupNum; i++) {
        system->RetireEmitterAll(i);
        system->RetireParticleAll(i);
    }
}

extern "C" void EffectManager_calcEffect(EffectManagerData* self, int idx) {
    EffectCreatorBase* creator = self->mCreators[idx];
    if (creator != NULL) {
        creator->calc();
    }
}

extern "C" void fn_80225108(EffectManagerData* self, const nw4r::math::VEC3* pos,
                            const nw4r::math::MTX34* view, int idx, f32 near, f32 far) {
    nw4r::ef::EffectSystem::GetInstance()->SetProcessCamera(*pos, *view, near, far);
    EffectCreatorBase* creator = self->mCreators[idx];
    if (creator != NULL) {
        creator->calc();
    }
}

extern "C" void EffectManager_garbageCollection() {
    nw4r::ef::EffectSystem::GetInstance()->mMemoryManager->GarbageCollection();
}

extern "C" void EffectManager_draw(EffectManagerData* self, void* drawInfo, int idx, u32 arg) {
    EffectCreatorBase* creator = self->mCreators[idx];
    if (creator != NULL) {
        creator->draw(drawInfo, arg);
    }
}

extern "C" void EffectManager_createEffect(EffectManagerData* self, void* info, int idx) {
    self->mCreators[idx]->create(info);
}

extern "C" EffectManagerData* EffectManager_construct(EffectManagerData* self, int num, EGG::Heap* heap) {
    self->mCreatorNum = num;
    self->mGroupNum = num * 4;
    strcpy(self->mName, lbl_802576B8);
    self->mCreators = new (heap, 4) EffectCreatorBase*[self->mCreatorNum];
    for (int i = 0; i < self->mCreatorNum; i++) {
        self->mCreators[i] = NULL;
    }
    self->_2C = 0;
    nw4r::ef::EffectSystem::GetInstance()->enable();
    return self;
}

extern "C" void fn_802252D4(void*, EffectObject* obj) {
    obj->mId += 0x10000;
}

extern "C" void fn_802252E4(void*, EffectObject* obj) {
    obj->mId += 0x10000;
}

extern "C" void fn_802252F4(void*, EffectObject* obj) {
    obj->mId += 0x10000;
}

extern "C" void fn_80225304(void*, EffectObject* obj) {
    obj->mId += 0x10000;
}

extern "C" void* MemoryManager_destroy(void* self, int flag) {
    if (self != NULL) {
        if (flag > 0) {
            ::operator delete(self);
        }
    }
    return self;
}
