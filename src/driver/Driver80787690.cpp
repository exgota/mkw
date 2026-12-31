#include <rk_types.h>
#include <egg/math/eggVector.hpp>
#include <geo/ClipInfoManager.hpp>
#include <nw4r/math/mathTypes.hpp>
#include <system/GameScreen.hpp>
#include <system/RaceGlobals.hpp>

using nw4r::math::VEC3;
using nw4r::math::VEC3Sub;
using nw4r::math::VEC3LenSq;
using nw4r::math::VEC3Dot;

extern "C" {
extern void* lbl_1_data_1EC28[];
void* __dt__Q23EGG8DisposerFv(void* self, s32 dtor);
u32 ClipInfoMgr_getArea8And9GroupIDs(const VEC3* pos, u32 area);
void* ClipInfoMgr_disposer__dt(void* self, s32 dtor);
void ClipInfo_init(ClipInfo* self, const VEC3* pos, s32 flag, u16 id, s32 area, u32 areaFlag, s32 player, f32 radius, f32 unused, f32 scale);
void ClipInfoMgr_updateScreenInfo(ClipScreenInfo* screen, GameScreen* camera);

extern s32 lbl_1_data_2020;
}

// from system/ClipInfoMgr.cpp

// 0x80787690 (0x40B) | ClipScreenInfo::__dt
extern "C" void* ClipScreenInfo_destroy(void* self, s32 flag) {
    if (self != 0 && flag > 0) {
        ::operator delete(self);
    }
    return self;
}

// 0x807876d0 (0xA4B) | ClipInfoMgr::__dt
#pragma dont_inline on
extern "C" ClipInfoManager* ClipInfoMgr_destroy(ClipInfoManager* self, s32 flag) {
    if (self != 0) {
        if (self != 0) {
            self->mVtable = lbl_1_data_1EC28;
            ClipInfoManager* inst = ClipInfoManager::spInstance;
            if (inst != 0) {
                ClipInfoManager::spInstance = 0;
                if (inst != 0) {
                    ClipInfoMgr_disposer__dt(inst, -1);
                    ::operator delete(inst);
                }
            }
            __dt__Q23EGG8DisposerFv(self, 0);
        }
        if (flag > 0) {
            ::operator delete(self);
        }
    }
    return self;
}
#pragma dont_inline reset

// 0x80787774 | ClipInfoMgr::Update
extern "C" void ClipInfoMgr_update(ClipInfoManager* self) {
    s32 players = lbl_1_data_2020;
    for (s32 i = 0; i < players; i++) {
        ClipInfoMgr_updateScreenInfo(&self->mScreens[i], lbl_1_bss_4188.getScreen(i));
    }

    VEC3 delta;
    for (s32 j = 0; j < self->mClipInfoCount; j++) {
        ClipInfo* info = &self->mClipInfos[j];
        u32 bits = info->mFlags;
        if ((bits & 0x20202020) == 0) {
            if (info->mAreaClip == 0) {
                bool doit = (RaceGlobals::frame <= 0 || (u32)(j & 7) == (u32)RaceGlobals::frameMod8);
                if (doit) {
                    if ((0x02020202 & ~bits) != 0) {
                        info->mAreaGroups = (u16)ClipInfoMgr_getArea8And9GroupIDs(info->mPos, 8);
                    }
                }
            }

            for (s32 k = 0; k < 4; k++) {
                u8* fp = info->mScreenFlags + k;
                if (k >= players || (*fp & 0x80)) {
                    *fp |= 1;
                } else {
                    ClipScreenInfo* pl = &self->mScreens[k];
                    *fp &= ~3;
                    VEC3Sub(&delta, info->mPos, &pl->mPos);
                    f32 mag = pl->mFovScaleSq * VEC3LenSq(&delta);
                    info->mCameraDistanceSquared[k] = mag;
                    if (mag > info->mFarDistanceSquared) {
                        *fp |= 3;
                    } else {
                        if (info->mAreaClip != 2) {
                            if ((info->mAreaGroups & pl->mGroupId) != 0) {
                                *fp |= 1;
                                continue;
                            }
                        }
                        u8 bit = (*fp >> 4) & 1;
                        if (VEC3Dot(&delta, &pl->mLeftNrm) > info->mRadius || VEC3Dot(&delta, &pl->mRightNrm) > info->mRadius) {
                            if (bit == 0 || VEC3Dot(&delta, &pl->mLeftDir) > info->mRadius || VEC3Dot(&delta, &pl->mRightDir) > info->mRadius) {
                                *fp |= 1;
                                continue;
                            }
                        }
                        if (bit != 0) {
                            continue;
                        }
                        if (VEC3Dot(&delta, &pl->mTopNrm) > info->mRadius || VEC3Dot(&delta, &pl->mBotNrm) > info->mRadius) {
                            *fp |= 1;
                        }
                    }
                }
            }
        }
    }
}

// 0x80787ab8 (0xD0B) | ClipInfoMgr::Insert
ClipInfo* ClipInfoManager::insert(EGG::Vector3f* position, bool isDynamic, AreaClip areaClip, u32 r7, s32 r8, f32 nearDistance,
                                  f32 maxSpeed, f32 farDistance) {
    if (mClipInfoCount >= mMaxClipInfos) {
        return 0;
    }
    ClipInfo* info = &mClipInfos[mClipInfoCount];
    u32 id = ClipInfoMgr_getArea8And9GroupIDs(position, 8);
    ClipInfo_init(info, position, isDynamic, (u16)id, areaClip, r7, r8, nearDistance, maxSpeed, farDistance);
    mClipInfoCount++;
    return info;
}

// from system/ClipInfoMgr.cpp

// 0x80787b88 (0x18B)
#pragma dont_inline on
extern "C" f32 fn_1_2777D4(ClipInfoManager* self, s32 index, f32 y) {
    return y - self->mScreens[index].mPos.y;
}
#pragma dont_inline reset

// from system/ClipInfoMgr.cpp

// 0x80787ba0 (0x38B) | ClipInfoMgr::CalcAreaType8Refs
#pragma dont_inline on
extern "C" u32 ClipInfoMgr_calcAreaType8Refs(ClipInfoManager*, ClipInfo* info) {
    u32 id = ClipInfoMgr_getArea8And9GroupIDs(info->mPos, 8);
    info->mAreaGroups = (u16)id;
    return id;
}
#pragma dont_inline reset
