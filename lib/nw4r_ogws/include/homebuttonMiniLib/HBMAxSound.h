#ifndef HOME_BUTTON_MINI_LIB_AX_SOUND_H
#define HOME_BUTTON_MINI_LIB_AX_SOUND_H
#include <types.h>

namespace homebutton {

void PlaySeq(int id);
void InitAxSound(const void* pArc, void* pMemBuf, u32 memSize);
void AxSoundMain();
void StopAllSeq();
void SetVolumeAllSeq(f32 gain);
void SetSoundMode(u32 mode);

} // namespace homebutton

#endif
