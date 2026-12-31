#include <rk_types.h>
#include <egg/core/eggAllocator.hpp>

namespace nw4r {
namespace snd {
struct SoundHeap {
  u8 pad[0x1C];
  void* mHead; // 0x1C (offset 0x20 inside SoundHeapMgr)
  bool IsValid() const { return mHead != NULL; }
  bool Create(void* startAddress, u32 size);
  void Destroy();
};
} // namespace snd
} // namespace nw4r

struct SoundHeapMgr {
  void* vt;                    // 0x00
  nw4r::snd::SoundHeap mHeap;  // 0x04
};

extern "C" {

void SoundHeapMgr_createSoundHeap(SoundHeapMgr* self, EGG::Allocator* allocator,
                                  u32 size);

void SoundHeapMgr_initialize(SoundHeapMgr* self, EGG::Heap* heap, u32 size) {
  EGG::Allocator allocator(heap, 0x20);
  SoundHeapMgr_createSoundHeap(self, &allocator, size);
}

void SoundHeapMgr_createSoundHeap(SoundHeapMgr* self, EGG::Allocator* allocator,
                                  u32 size) {
  if (!self->mHeap.IsValid()) {
    void* ptr = allocator->alloc(size);
    if (ptr != NULL) {
      self->mHeap.Create(ptr, size);
    }
  }
}

void SoundHeapMgr_destroySoundHeap(SoundHeapMgr* self) {
  self->mHeap.Destroy();
}

} // extern "C"
