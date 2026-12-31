#include <rk_types.h>
extern "C" u8 sInstance__Q25Audio7Manager[];
extern "C" u8 __vt__Q25Audio9ActorBase[];
extern "C" void* lbl_1_data_15FB8[];

extern "C" u32 __ct__Q23EGG12Audio3DActorFRQ34nw4r3snd18SoundArchivePlayerRQ34nw4r3snd14Sound3DManager(u32 self, u32 a, u32 b);
extern "C" void __construct_array(u32 ptr, u32 ctor, u32 dtor, u32 size, u32 count);
extern "C" void AudioHandle_construct(u8* self);
extern "C" void fn_1_1E73CC(u8* self, s32 flag);
extern "C" void __ct__Q25Audio15LinkedRaceActorFv(u32 self);
extern "C" void AudioLinkedRaceActor_destroy(u32 self, u32 arg1);
extern "C" void __destroy_arr(u32 ptr, u32 fn, u32 size, u32 count);
extern "C" void Audio3DActor_destroy_80210530(u32 self, u32 arg1);
extern "C" void* __dl__FPv(void* p);

// 0x8070ca8c (0xAC) | Audio::ObjectActor::__ct
struct ObjectActorLayout {
    void** vtable;
    u8 pad04[0x50];
    void** ambientTable;
    u8 pad58[0x28];
    u8 handles[0x10];
    u32 count;
    struct Link {
        void** table;
        u8 pad04[8];
        u32 type;
        u8 pad10[0x10];
    } link;
    u32 fieldB4;
};

#pragma push
#pragma opt_prelinearize off
extern "C" u32 __ct__Q25Audio11ObjectActorFv(ObjectActorLayout* self) {
    u8* mgr = *(u8**)sInstance__Q25Audio7Manager;
    __ct__Q23EGG12Audio3DActorFRQ34nw4r3snd18SoundArchivePlayerRQ34nw4r3snd14Sound3DManager((u32)self, *(u32*)(mgr + 0x5BC), (u32)(mgr + 0x6BC));
    void** vt = (void**)__vt__Q25Audio9ActorBase;
    self->vtable = vt;
    self->ambientTable = vt + 7;
    __construct_array((u32)self->handles, (u32)AudioHandle_construct, (u32)fn_1_1E73CC, 4, 4);
    self->count = 4;
    __ct__Q25Audio15LinkedRaceActorFv((u32)&self->link);
    ObjectActorLayout::Link* const& binding = &self->link;
    void** vt2 = (void**)lbl_1_data_15FB8;
    self->vtable = vt2;
    void** amb = vt2 + 7;
    self->ambientTable = amb;
    void** linked = vt2 + 31;
    self->link.table = linked;
    self->fieldB4 = 0;
    binding->type = 0;
    return (u32)self;
}
#pragma pop

// 0x8070cb38 (0x40)
extern "C" void* fn_1_1FC784(u8* self, s32 flag) {
    if (self != 0 && flag > 0)
        __dl__FPv(self);
    return self;
}

// 0x8070cb78 (0x90) | Audio::ObjectActor::__dt
extern "C" u32 __dt__Q25Audio11ObjectActorFv(u32 self, s32 flag) {
    if (self != 0) {
        if ((s32)self != 0) {
            if (self) {
                AudioLinkedRaceActor_destroy(self + 0x94, 0);
                if (self != 0) {
                    __destroy_arr(self + 0x80, (u32)fn_1_1E73CC, 4, 4);
                    Audio3DActor_destroy_80210530(self, 0);
                }
            }
        }
        if (flag > 0)
            __dl__FPv((void*)self);
    }
    return self;
}

extern "C" {
void detail_SetupSound__Q34nw4r3snd10SoundActorFPQ34nw4r3snd11SoundHandleUlbPCQ44nw4r3snd14SoundStartable9StartInfo();
void detail_ConvertLabelStringToSoundId__Q34nw4r3snd10SoundActorFPCc();
void AudioObjectActor_setupSound();
void detail_SetupSoundWithAmbientInfo__Q34nw4r3snd10SoundActorFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfoPQ54nw4r3snd6detail10BasicSound11AmbientInfoPv();
void AudioObjectActor_destroy_thunk();
void AudioRaceActor_detail_UpdateAmbientArg_807025C8();
void AudioRaceActor_detail_UpdateAmbientArg_80701794();
void AudioActor_4_setPosition();
void AudioActor_4_tryStartSound_807017F8();
void AudioActor_4_tryStopAndStartSound_807019D0();
void AudioActor_4_tryStartSound_80701884();
void AudioActor_4_tryStopAndStartSound_80701A64();
void AudioActor_4_tryStartSound_80701910();
void AudioActor_4_tryStopAndStartSound_80701AF8();
void AudioActor_4_tryHoldSound_80701BB4();
void AudioActor_4_tryHoldSound_u32_handleId_();
void AudioActor_4_tryHoldSound_80701C9C();
void AudioActor_4_tryHoldSound_u3l_handleId_();
void AudioActor_4_tryHoldSound_80701D84();
void AudioActor_4_tryHoldSound_str_handleId_();
void AudioActor_4_tryPrepareSound_80702014();
void AudioActor_4_tryStopAndPrepareSound_807021EC();
void AudioActor_4_tryPrepareSound_807020A0();
void AudioActor_4_tryStopAndPrepareSound_80702280();
void AudioActor_4_tryPrepareSound_8070212C();
void AudioActor_4_tryStopAndPrepareSound_80702314();
void AudioObjectActor_link_thunk();
void AudioObjectActor_unlink_thunk();
void AudioObjectActor_update_thunk();
void AudioRaceActor_getPosition_80702668();
void AudioRaceActor_reset();
void AudioRaceActor_updateUserParam_80702658();
void AudioRaceActor_updateUserParam2_80702650();
void AudioObjectActor_disableConditional_thunk();
void AudioObjectActor_updateUserParam3_thunk();
void AudioLinkedRaceActor_setSoundParams();
void AudioObjectActor_startSoundLimited_thunk();
void AudioObjectActor_holdSoundLimited_thunk();
void AudioRaceActor_stopAllSound_80702628();
void AudioObjectActor_startNew_thunk();
void AudioRaceActor_startSound_807013A0();
void AudioRaceActor_holdSound_80701398();
void AudioRaceActor_stopSound();
void AudioRaceActor_startSound_807025F8();
void AudioRaceActor_startSound_80702600();
void AudioRaceActor_holdSound_807025E8();
void AudioRaceActor_holdSound_807025F0();
void AudioSimpleRaceActor_setupBRASD_thunk();
void AudioSimpleRaceActor_updateBRASDFrame_thunk();
void AudioObjectActor_startNewSoundLimited();
void AudioObjectActor_startSoundLimited();
void AudioObjectActor_holdSoundLimited();
void AudioRaceActor_stopAllSound_807016FC();
void AudioRaceActor_startSound_80701154();
void AudioRaceActor_startSound_807011E0();
void fn_1_1F0EC0();
void AudioRaceActor_holdSound_80701300();
void AudioKartActor_reset();
void AudioRaceActor_getPosition_80701760();
void AudioRaceActor_updateUserParam_80701768();
void AudioRaceActor_updateUserParam2_8070177C();
void AudioObjectActor_disableConditional();
void AudioObjectActor_updateUserParam3();
void AudioSimpleRaceActor_setupBRASD();
void AudioSimpleRaceActor_updateBRASDFrame();
void AudioObjectActor_update();
void AudioObjectActor_link();
void AudioObjectActor_unlink();

void* lbl_1_data_15FB8[] = {
    0,
    0,
    (void*)__dt__Q25Audio11ObjectActorFv,
    (void*)detail_SetupSound__Q34nw4r3snd10SoundActorFPQ34nw4r3snd11SoundHandleUlbPCQ44nw4r3snd14SoundStartable9StartInfo,
    (void*)detail_ConvertLabelStringToSoundId__Q34nw4r3snd10SoundActorFPCc,
    (void*)AudioObjectActor_setupSound,
    (void*)detail_SetupSoundWithAmbientInfo__Q34nw4r3snd10SoundActorFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfoPQ54nw4r3snd6detail10BasicSound11AmbientInfoPv,
    0,
    0,
    (void*)AudioObjectActor_destroy_thunk,
    (void*)AudioRaceActor_detail_UpdateAmbientArg_807025C8,
    (void*)AudioRaceActor_detail_UpdateAmbientArg_80701794,
    (void*)AudioActor_4_setPosition,
    (void*)AudioActor_4_tryStartSound_807017F8,
    (void*)AudioActor_4_tryStopAndStartSound_807019D0,
    (void*)AudioActor_4_tryStartSound_80701884,
    (void*)AudioActor_4_tryStopAndStartSound_80701A64,
    (void*)AudioActor_4_tryStartSound_80701910,
    (void*)AudioActor_4_tryStopAndStartSound_80701AF8,
    (void*)AudioActor_4_tryHoldSound_80701BB4,
    (void*)AudioActor_4_tryHoldSound_u32_handleId_,
    (void*)AudioActor_4_tryHoldSound_80701C9C,
    (void*)AudioActor_4_tryHoldSound_u3l_handleId_,
    (void*)AudioActor_4_tryHoldSound_80701D84,
    (void*)AudioActor_4_tryHoldSound_str_handleId_,
    (void*)AudioActor_4_tryPrepareSound_80702014,
    (void*)AudioActor_4_tryStopAndPrepareSound_807021EC,
    (void*)AudioActor_4_tryPrepareSound_807020A0,
    (void*)AudioActor_4_tryStopAndPrepareSound_80702280,
    (void*)AudioActor_4_tryPrepareSound_8070212C,
    (void*)AudioActor_4_tryStopAndPrepareSound_80702314,
    0,
    0,
    (void*)AudioObjectActor_link_thunk,
    (void*)AudioObjectActor_unlink_thunk,
    (void*)AudioObjectActor_update_thunk,
    (void*)AudioRaceActor_getPosition_80702668,
    (void*)AudioRaceActor_reset,
    (void*)AudioRaceActor_updateUserParam_80702658,
    (void*)AudioRaceActor_updateUserParam2_80702650,
    (void*)AudioObjectActor_disableConditional_thunk,
    (void*)AudioObjectActor_updateUserParam3_thunk,
    (void*)AudioLinkedRaceActor_setSoundParams,
    (void*)AudioObjectActor_startSoundLimited_thunk,
    (void*)AudioObjectActor_holdSoundLimited_thunk,
    (void*)AudioRaceActor_stopAllSound_80702628,
    (void*)AudioObjectActor_startNew_thunk,
    (void*)AudioRaceActor_startSound_807013A0,
    (void*)AudioRaceActor_holdSound_80701398,
    (void*)AudioRaceActor_stopSound,
    (void*)AudioRaceActor_startSound_807025F8,
    (void*)AudioRaceActor_startSound_80702600,
    (void*)AudioRaceActor_holdSound_807025E8,
    (void*)AudioRaceActor_holdSound_807025F0,
    (void*)AudioSimpleRaceActor_setupBRASD_thunk,
    (void*)AudioSimpleRaceActor_updateBRASDFrame_thunk,
    (void*)AudioObjectActor_startNewSoundLimited,
    (void*)AudioObjectActor_startSoundLimited,
    (void*)AudioObjectActor_holdSoundLimited,
    (void*)AudioRaceActor_stopAllSound_807016FC,
    (void*)AudioRaceActor_startSound_80701154,
    (void*)AudioRaceActor_startSound_807011E0,
    (void*)fn_1_1F0EC0,
    (void*)AudioRaceActor_holdSound_80701300,
    (void*)AudioKartActor_reset,
    (void*)AudioRaceActor_getPosition_80701760,
    (void*)AudioRaceActor_updateUserParam_80701768,
    (void*)AudioRaceActor_updateUserParam2_8070177C,
    (void*)AudioObjectActor_disableConditional,
    (void*)AudioObjectActor_updateUserParam3,
    (void*)AudioSimpleRaceActor_setupBRASD,
    (void*)AudioSimpleRaceActor_updateBRASDFrame,
    (void*)AudioObjectActor_update,
    (void*)AudioObjectActor_link,
    (void*)AudioObjectActor_unlink,
    0,
};
}
