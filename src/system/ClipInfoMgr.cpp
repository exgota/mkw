// First-draft C++ lifted from StaticR disassembly by ppc_draft.py
// TU: system/ClipInfoMgr.cpp
// .text: 0x80786fc0..0x8078b540 (17792 bytes, 42 functions)
// Disassembly: build/RMCP01/StaticR/asm/system/ClipInfoMgr.s
// Symbol/class names referenced from Pulsar (MIT, read-only): 25/42 fns
// Pulsar header hints: 3D/ClipInfoMgr.hpp, Kart/KartLink.hpp, Objects/Object.hpp, 3D/Model/Awards.hpp

#include <rk_types.h>

// Pure-virtual dispatch interfaces (emit exact MWCC r12 vtable calls)
struct _VC_0_8_2_0_int {
    virtual u32 call(u32) = 0;
};
struct _VC_0_C_2_0_void {
    virtual void _p0() = 0;
    virtual void call(u32) = 0;
};
struct _VC_0_18_1_0_void {
    virtual void _p0() = 0;
    virtual void _p1() = 0;
    virtual void _p2() = 0;
    virtual void _p3() = 0;
    virtual void call() = 0;
};

extern "C" {

// External data / rodata / bss references
extern u8 RKSystem_ey[];
extern u8 TYPE_NAME__Q34nw4r3g3d12AnmObjChrRes[];
extern u8 lbl_1_bss_4188[];
extern u8 spInstance__18ShadowModelManager[];
extern u8 spInstance__15ClipInfoManager[];
extern u8 frame__11RaceGlobals[];
extern u8 frameMod8__11RaceGlobals[];
extern u8 lbl_1_data_1BCC[];
extern u8 lbl_1_data_1BD8[];
extern u8 lbl_1_data_1BF4[];
extern u8 lbl_1_data_1EC28[];
extern u8 lbl_1_data_2020[];
extern u8 lbl_1_data_2B00[];
extern u8 lbl_1_data_2B24[];
extern u8 lbl_1_rodata_150E8[];
extern u8 lbl_1_rodata_150FC[]; // 340282350000000000000000000000000000000
extern u8 lbl_802A4148[];
extern u8 sInstance__Q22UI10SectionMgr[];
extern u8 spInstance__Q26System10RaceConfig[];
extern u8 spInstance__Q26System11RaceManager[];
extern u8 spInstance__Q26System9CourseMap[];

// External function declarations
extern f32 FrSqrt(f32);
extern u32 GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc(u32, u32);
extern void List_Append__Q24nw4r2utFPQ34nw4r2ut4ListPv(u32, u32);
extern u32 List_GetNext__Q24nw4r2utFPCQ34nw4r2ut4ListPCv(u32, u32);
extern u32 List_GetNth__Q24nw4r2utFPCQ34nw4r2ut4ListUs(u32, u32);
extern u32 List_GetPrev__Q24nw4r2utFPCQ34nw4r2ut4ListPCv(u32, u32);
extern void List_Init__Q24nw4r2utFPQ34nw4r2ut4ListUs(u32, u32);
extern void List_Insert__Q24nw4r2utFPQ34nw4r2ut4ListPvPv(u32, u32, u32);
extern void List_Remove__Q24nw4r2utFPQ34nw4r2ut4ListPv(u32, u32);
extern u32 PSMTXInverse(u32, u32);
extern void PSVECCrossProduct(u32, u32, u32);
extern void Panic(u32, u32, u32);
extern void SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(u32, u32, u32);
extern void SinCosFIdx__Q24nw4r4mathFPfPff(u32, u32, f32);
extern void VEC3TransformNormal__Q24nw4r4mathFPQ34nw4r4math4VEC3PCQ34nw4r4math5MTX34PCQ34nw4r4math4VEC3(u32, u32, u32);
extern f32 VEC3_sub(u32, u32, u32);
extern void VWarning(u32, u32, u32, u32);
extern f32 Vec3_add(u32, u32, u32);
extern void Vec3_fromScale(u32, u32, f32);
extern void Vec3_scale(u32, u32, f32);
extern u32 __construct_new_array(u32, u32, u32, u32, u32);
extern u32 __ct__Q23EGG8DisposerFv(u32);
extern void __dl__FPv(u32);
extern u32 __dt__Q23EGG8DisposerFv(u32, u32);
extern u32 __nw__FUl(u32);
extern u32 __nwa__FUl(u32);
extern u32 __ct__13MiiHeadsModelFUlP13ModelDirectorUlPQ26System3Miil(u32, u32, u32, u32, u32, u32);
extern u32 MiiHeadsModel_setExpression(u32, u32);
extern u32 lim_sprintf(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
extern f32 fn_1_2CE818(u32, u32, u32, u32);
extern void fn_1_2CEAD8(u32, f32);
extern u32 getAnm__11AnmDirectorFUs(u32, u32);
extern void play__11AnmDirectorFUsff(u32, u32, f32, f32);
extern u32 stop__11AnmDirectorF7AnmType(u32, u32);
extern u32 __ct__13ModelDirectorFUlUl(u32, u32, u32);
extern u32 bindResFile__13ModelDirectorFRQ34nw4r3g3d7ResFileUlPCc(u32, u32, u32);
extern void load__13ModelDirectorFPCcRQ34nw4r3g3d7ResFileP5Light(u32, u32, u32, u32);
extern void loadWithOption__13ModelDirectorFPCcRQ34nw4r3g3d7ResFileUlP5Light(u32, u32, u32, u32, u32);
extern void loadMat1Shp1__13ModelDirectorFPCcRQ34nw4r3g3d7ResFileP5Light(u32, u32, u32, u32);
extern void linkAnimation__13ModelDirectorFUsQ34nw4r3g3d7ResFilePCc7AnmTypebPCclUc(u32, u32, u32, u32, u32, u32, u32, u32);
extern void linkEmptyAnimation__13ModelDirectorFUs(u32, u32);
extern u32 __ct__19ShadowModelDirectorFUl(u32, u32);
extern void insertModel__18ShadowModelManagerFP19ShadowModelDirector(u32, u32);
extern u32 getArea__Q26System9CourseMapCFUs(u32, u32);
extern u32 getCharacterName__6SystemFQ26System11CharacterId(u32, u32);
extern u32 getCharacterWeightClass(u32);
extern u32 isInside__Q26System15MapdataAreaBaseCFRCQ23EGG8Vector3f(u32, u32);
extern void GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc(u32);
extern void GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc(u32);
extern f32 makeST__Q23EGG9Matrix34fFRCQ23EGG8Vector3fRCQ23EGG8Vector3f(u32, u32, u32);
extern f32 makeS__Q23EGG9Matrix34fFRCQ23EGG8Vector3f(u32, u32);
extern f32 makeT__Q23EGG9Matrix34fFRCQ23EGG8Vector3f(u32, u32);
extern f32 nextF32__Q24Util6RandomFf(u32, f32);
extern u32 resFileExists__13ModelDirectorFUlPCc(u32, u32);

// Forward declarations for intra-TU calls
u32 ClipInfoMgr_getArea8And9GroupIDs(u32 self, u32 arg1);
u32 ClipInfoMgr_updateScreenInfo(u32 self, u32 arg1);
u32 ClipInfoMgr_normalizeVector(u32 self, u32 arg1);
u32 ClipInfoMgr_disposer__dt(u32 self, u32 arg1);
u32 RenderGroupManager_createInstance();
u32 ClipInfoMgr_destroyInstance(u32 self, u32 arg1);
u32 ClipInfoMgr_construct(u32 self);
void ClipScreenInfo_construct();
void* ClipScreenInfo_destroy(u8* self, s32 flag);
u32 ClipInfoMgr_destroy(u32 self, u32 arg1);
void ClipInfoMgr_update(u32 self);
u32 insert__15ClipInfoManagerFPQ23EGG8Vector3fbQ215ClipInfoManager8AreaClipUllfff(u32 self, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, f32 farg0, f32 farg1, f32 farg2);
f32 fn_1_2777D4(u32 self, u32 arg1, f32 farg0);
u32 ClipInfoMgr_calcAreaType8Refs(u32 self, u32 arg1);
void ClipInfo_construct(u8* self);
void* ClipInfo_destroy(u8* self, s32 flag);
void ClipInfo_init(u32 self, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, f32 farg0, f32 farg1, f32 farg2);
f32 fn_1_277950(u32 self, u32 arg1);
f32 fn_1_277964(u32 self);
u32 fn_1_27799C(u32 self);

// 0x80786fc0 (0xBCB) | ClipInfoMgr::GetArea8And9GroupIDs
#pragma dont_inline on
u32 ClipInfoMgr_getArea8And9GroupIDs(u32 self, u32 arg1) {
    u32 sv0, sv1, sv2, sv3, sv4, sv5, sv6, sv7;
    u32 v0;
    sv7 = self;
    sv6 = arg1;
    sv4 = 0;
    sv5 = 0;
    sv3 = *(u32*)(spInstance__Q26System9CourseMap);
    self = *(u32*)((u8*)sv3 + 0x2C);
    if ((s32)self != 0) {
        sv1 = *(u16*)((u8*)self + 4);
    } else {
        sv1 = 0;
    }
    sv0 = 1;
    goto L_00276CA4;
L_00276C54:
    self = sv3;
    arg1 = (u16)sv5;
    self = (u32)getArea__Q26System9CourseMapCFUs(self, arg1);
    if ((s32)self == 0) goto L_00276CA0;
    arg1 = *(u32*)((u8*)self + 4);
    v0 = *(u8*)((u8*)arg1 + 1);
    if ((s32)sv6 != (s32)v0) goto L_00276CA0;
    v0 = (u32)(s32)*(s16*)((u8*)arg1 + 0x28);
    sv2 = sv0 << v0;
    v0 = sv4 & sv2;
    if ((s32)v0 != 0) goto L_00276CA0;
    arg1 = sv7;
    self = (u32)isInside__Q26System15MapdataAreaBaseCFRCQ23EGG8Vector3f(self, arg1);
    if ((s32)self == 0) goto L_00276CA0;
    v0 = sv4 | sv2;
    sv4 = (u16)v0;
L_00276CA0:
    sv5 = sv5 + 1;
L_00276CA4:
    v0 = (u16)sv5;
    if ((u32)v0 < (u32)sv1) goto L_00276C54;
    self = sv4;
    return (u32)self;
}
#pragma dont_inline reset

} // extern "C"
