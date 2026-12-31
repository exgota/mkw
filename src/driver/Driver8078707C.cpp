#include <rk_types.h>
#include <egg/math/eggVector.hpp>
#include <geo/ClipInfoManager.hpp>
#include <nw4r/math/mathTriangular.hpp>
#include <nw4r/math/mathTypes.hpp>

using nw4r::math::VEC3;

struct ClipViewMtx {
    u8 pad00[4];
    Mtx mtx;
};

struct ClipCamera {
    u8 pad00[0x8];
    f32 width;            // 0x08
    f32 height;           // 0x0C
    f32 fov;              // 0x10
    u8 pad14[0x4];
    f32 farPlane;         // 0x18
    u8 pad1C[0x50];
    ClipViewMtx* viewMtx; // 0x6C
};

ClipInfoManager* ClipInfoManager::spInstance;

extern "C" {
extern void* lbl_1_data_1EC28[];
extern const EGG::Vector3f RKSystem_ey;
f32 FrSqrt(f32 x);
void fn_1_2CE818(const VEC3* a, const EGG::Vector3f* b, const VEC3* c, VEC3* d);
u16 ClipInfoMgr_getArea8And9GroupIDs(ClipScreenInfo* self, s32 arg1);

void* __ct__Q23EGG8DisposerFv(void* self);
void __dl__FPv(void* p);
void* __dt__Q23EGG8DisposerFv(void* self, s32 dtor);
void* __nw__FUl(u32 size);
void* __nwa__FUl(u32 size);
void* __construct_new_array(void* mem, void* ctor, void* dtor, u32 size, u32 count);
void* ClipInfoMgr_destroy(ClipInfoManager* self, s32 arg1);
void ClipInfo_construct(void* self);
void ClipInfo_destroy(void* self, s32 arg1);
void ClipScreenInfo_construct();
void ClipScreenInfo_destroy(void* self, s32 arg1);
void ClipInfoMgr_destroyInstance();
bool ClipInfoMgr_normalizeVector(VEC3* dst, VEC3 v);
}

inline void setVec(VEC3* dst, f32 x, f32 y, f32 z) {
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

extern "C" void ClipInfoMgr_updateScreenInfo(ClipScreenInfo* self, ClipCamera* cam) {
    f32 zero = 0.0f;
    (void)zero;
    f32 sinVal;
    f32 cosVal;
    VEC3 cross;
    nw4r::math::MTX34 invMtx;

    PSMTXInverse(cam->viewMtx->mtx, invMtx.mtx);
    self->mPos.x = invMtx.mtx[0][3];
    self->mPos.y = invMtx.mtx[1][3];
    self->mPos.z = invMtx.mtx[2][3];
    self->mFarPlane = cam->farPlane;

    f32 aspect = cam->width / cam->height;
    f32 fov = cam->fov;
    nw4r::math::SinCosFIdx(&sinVal, &cosVal, (256.0f / 360.0f) * fov);

    f32 clamped = (fov > 55.0f) ? 55.0f : fov;
    f32 t = (1.0f / 55.0f) * clamped;
    self->mFovScaleSq = t * t;

    setVec(&self->mLeftNrm, -cosVal, 0.0f, sinVal * aspect);
    nw4r::math::VEC3TransformNormal(&self->mLeftNrm, &invMtx, &self->mLeftNrm);
    ClipInfoMgr_normalizeVector(&self->mLeftNrm, self->mLeftNrm);

    setVec(&self->mRightNrm, cosVal, 0.0f, sinVal * aspect);
    nw4r::math::VEC3TransformNormal(&self->mRightNrm, &invMtx, &self->mRightNrm);
    ClipInfoMgr_normalizeVector(&self->mRightNrm, self->mRightNrm);

    PSVECCrossProduct((const Vec*)&self->mLeftNrm, (const Vec*)&self->mRightNrm, (Vec*)&cross);
    ClipInfoMgr_normalizeVector(&cross, cross);

    fn_1_2CE818(&cross, &RKSystem_ey, &self->mLeftNrm, &self->mLeftDir);
    fn_1_2CE818(&cross, &RKSystem_ey, &self->mRightNrm, &self->mRightDir);

    setVec(&self->mTopNrm, 0.0f, cosVal, sinVal);
    nw4r::math::VEC3TransformNormal(&self->mTopNrm, &invMtx, &self->mTopNrm);

    setVec(&self->mBotNrm, 0.0f, -cosVal, sinVal);
    nw4r::math::VEC3TransformNormal(&self->mBotNrm, &invMtx, &self->mBotNrm);

    self->mGroupId = ClipInfoMgr_getArea8And9GroupIDs(self, 9);
}

// 0x807872c0 (0x80B) | ClipInfoMgr::NormalizeVector
#pragma auto_inline off
extern "C" bool ClipInfoMgr_normalizeVector(VEC3* dst, VEC3 v) {
    f32 len = nw4r::math::VEC3LenSq(&v);
    if (len > 0.0f) {
        f32 scale = FrSqrt(len);
        nw4r::math::VEC3Scale(dst, &v, scale);
        return true;
    }
    return false;
}
#pragma auto_inline reset

// 0x80787340 (0x12CB) | ClipInfoMgr::Disposer::__dt
extern "C" ClipInfoManager* ClipInfoMgr_disposer__dt(ClipInfoManager* self, s32 flag) {
    ClipInfoManager* thiz = self;
    s32 dtorFlag = flag;
    if (self != 0) {
        void* vtbl = lbl_1_data_1EC28;
        self->mVtable = vtbl;
        ClipInfoManager* inst0 = ClipInfoManager::spInstance;
        if (inst0 != 0) {
            ClipInfoManager* nullPtr = 0;
            ClipInfoManager::spInstance = nullPtr;
            if (inst0 != 0) {
                if (inst0 != 0) {
                    inst0->mVtable = vtbl;
                    ClipInfoManager* inst1 = ClipInfoManager::spInstance;
                    if (inst1 != 0) {
                        ClipInfoManager::spInstance = nullPtr;
                        if (inst1 != 0) {
                            if (inst1 != 0) {
                                inst1->mVtable = vtbl;
                                ClipInfoManager* inst2 = ClipInfoManager::spInstance;
                                if (inst2 != 0) {
                                    ClipInfoManager::spInstance = nullPtr;
                                    if (inst2 != 0) {
                                        if (inst2 != 0) {
                                            inst2->mVtable = vtbl;
                                            ClipInfoManager* inst3 = ClipInfoManager::spInstance;
                                            if (inst3 != 0) {
                                                ClipInfoManager::spInstance = nullPtr;
                                                if (inst3 != 0) {
                                                    if (inst3 != 0) {
                                                        inst3->mVtable = vtbl;
                                                        ClipInfoMgr_destroyInstance();
                                                        __dt__Q23EGG8DisposerFv(inst3, 0);
                                                    }
                                                    __dl__FPv(inst3);
                                                }
                                            }
                                            __dt__Q23EGG8DisposerFv(inst2, 0);
                                        }
                                        __dl__FPv(inst2);
                                    }
                                }
                                __dt__Q23EGG8DisposerFv(inst1, 0);
                            }
                            __dl__FPv(inst1);
                        }
                    }
                    __dt__Q23EGG8DisposerFv(inst0, 0);
                }
                __dl__FPv(inst0);
            }
        }
        __dt__Q23EGG8DisposerFv(thiz, 0);
        if (dtorFlag > 0) {
            __dl__FPv(thiz);
        }
    }
    return thiz;
}

// 0x8078746c (0xCCB) | ClipInfoMgr::CreateInstance
extern "C" ClipInfoManager* RenderGroupManager_createInstance() {
    if (ClipInfoManager::spInstance == 0) {
        ClipInfoManager* obj = (ClipInfoManager*)__nw__FUl(0x20);
        if (obj != 0) {
            __ct__Q23EGG8DisposerFv(obj);
            obj->mVtable = lbl_1_data_1EC28;
            obj->mMaxClipInfos = 0x200;
            void* mem = __nwa__FUl((u32)obj->mMaxClipInfos * 0x24 + 0x10);
            obj->mClipInfos = (ClipInfo*)__construct_new_array(mem, (void*)ClipInfo_construct, (void*)ClipInfo_destroy, 0x24, 0x200);
            obj->mClipInfoCount = 0;
            void* scrMem = __nwa__FUl(0x190);
            obj->mScreens = (ClipScreenInfo*)__construct_new_array(scrMem, (void*)ClipScreenInfo_construct, (void*)ClipScreenInfo_destroy, 0x60, 4);
        }
        ClipInfoManager::spInstance = obj;
    }
    return ClipInfoManager::spInstance;
}

// 0x80787538 (0xB4B) | ClipInfoMgr::DestroyInstance
#pragma dont_inline on
extern "C" void ClipInfoMgr_destroyInstance() {
    ClipInfoManager* sv0 = ClipInfoManager::spInstance;
    if (sv0 != 0) {
        ClipInfoManager* nullPtr = 0;
        ClipInfoManager::spInstance = nullPtr;
        if (sv0 != 0) {
            if (sv0 != 0) {
                void* vtbl = lbl_1_data_1EC28;
                sv0->mVtable = vtbl;
                ClipInfoManager* sv1 = ClipInfoManager::spInstance;
                if (sv1 != 0) {
                    ClipInfoManager::spInstance = nullPtr;
                    if (sv1 != 0) {
                        if (sv1 != 0) {
                            sv1->mVtable = vtbl;
                            ClipInfoManager* sv2 = ClipInfoManager::spInstance;
                            if (sv2 != 0) {
                                ClipInfoManager::spInstance = nullPtr;
                                ClipInfoMgr_destroy(sv2, 1);
                            }
                            __dt__Q23EGG8DisposerFv(sv1, 0);
                        }
                        __dl__FPv(sv1);
                    }
                }
                __dt__Q23EGG8DisposerFv(sv0, 0);
            }
            __dl__FPv(sv0);
        }
    }
}
#pragma dont_inline reset

// 0x807875ec (0xA0B) | ClipInfoMgr::__ct
extern "C" ClipInfoManager* ClipInfoMgr_construct(ClipInfoManager* self) {
    __ct__Q23EGG8DisposerFv(self);
    self->mMaxClipInfos = 0x200;
    u32 count = (u32)self->mMaxClipInfos;
    self->mVtable = lbl_1_data_1EC28;
    void* mem = __nwa__FUl(count * 0x24 + 0x10);
    self->mClipInfos = (ClipInfo*)__construct_new_array(mem, (void*)ClipInfo_construct, (void*)ClipInfo_destroy, 0x24, 0x200);
    self->mClipInfoCount = 0;
    void* scrMem = __nwa__FUl(0x190);
    self->mScreens = (ClipScreenInfo*)__construct_new_array(scrMem, (void*)ClipScreenInfo_construct, (void*)ClipScreenInfo_destroy, 0x60, 4);
    return self;
}

// 0x8078768c (0x4B) | ClipScreenInfo::__ct
extern "C" void ClipScreenInfo_construct() {}

extern "C" void* lbl_1_data_1EC28[] = {
    0,
    0,
    (void*)ClipInfoMgr_disposer__dt,
};
