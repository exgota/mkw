// Singleton creation of EGG's effect manager.
#include <rk_types.h>

namespace EGG {
class Heap {
public:
    static Heap* sCurrentHeap;
};
} // namespace EGG

struct EffectManagerData {
    u8 _00[0x30];
};

void* operator new(size_t size, EGG::Heap* heap, int align);

extern "C" {
EffectManagerData* lbl_80386E30;
void EffectResource_initialize();
EffectManagerData* EffectManager_construct(EffectManagerData* self, int num, EGG::Heap* heap);
}

extern "C" EffectManagerData* EffectManager_create(int num, EGG::Heap* heap) {
    if (lbl_80386E30 == NULL) {
        EffectResource_initialize();
        if (heap == NULL) {
            heap = EGG::Heap::sCurrentHeap;
        }
        EffectManagerData* manager =
            static_cast<EffectManagerData*>(operator new(sizeof(EffectManagerData), heap, 4));
        if (manager != NULL) {
            manager = EffectManager_construct(manager, num, heap);
        }
        lbl_80386E30 = manager;
    }
    return lbl_80386E30;
}
