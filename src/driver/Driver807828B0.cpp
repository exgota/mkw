#define VEC3_DTOR_INLINE
#include <rk_types.h>
#include <egg/math/eggMath.hpp>
#include <egg/math/eggMatrix.hpp>
#include <egg/math/eggVector.hpp>
#include <nw4r/g3d/g3d_resmdl.hpp>
#include <kart/KartObjectManager.hpp>
#include <system/RaceManager.hpp>

typedef EGG::Vector3f Vec3;

struct Plane {
    Vec3 normal;
    f32 distance;
};

struct MapObjMgrView {
    u8 unk_00[0x54];
    u8 unk_54;
};

struct ScnMdlSimpleView {
    u8 unk_00[0xEC];
    EGG::Matrix34f* worldMtxArray;
};

struct ScnObjHolder {
    ScnMdlSimpleView* scnMdl;
    s32 type;
};

struct ModelWrapper {
    u8 unk_00[0xC];
    nw4r::g3d::ResMdl resMdl;
    ScnObjHolder* holder;
};

extern "C" {
extern const char lbl_1_data_19CC8[];
extern const char lbl_1_data_19CE8[];
extern MapObjMgrView* spInstance__13MapObjManager;

Vec3 VEC3_sub(const Vec3& a, const Vec3& b);
}

static inline Kart::KartObjectManager* kartMgrReload() {
    return *(Kart::KartObjectManager* const*)&Kart::KartObjectManager::spInstance;
}

// 0x80782a2c
extern "C" s32 fn_1_272678(const Vec3* pos, f32 maxDist) {
    for (s32 i = 0; i < Kart::KartObjectManager::spInstance->getCount(); i++) {
        if (!kartMgrReload()->getObject(i)->isLocal()) {
            continue;
        }
        Vec3 d = VEC3_sub(Kart::KartObjectManager::spInstance->getObject(i)->getPos(), *pos);
        f32 len = EGG::Math<f32>::sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
        if (maxDist > len) {
            return i;
        }
    }
    return -1;
}

// 0x80782b08
extern "C" s32 fn_1_272754(const Vec3* pos, f32 maxDist) {
    s32 best = -1;
    for (s32 i = 0; i < Kart::KartObjectManager::spInstance->getCount(); i++) {
        if (!kartMgrReload()->getObject(i)->isLocal()) {
            continue;
        }
        Vec3 d = VEC3_sub(Kart::KartObjectManager::spInstance->getObject(i)->getPos(), *pos);
        f32 len = EGG::Math<f32>::sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
        if (maxDist > len) {
            best = i;
            maxDist = EGG::Math<f32>::sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
        }
    }
    return best;
}

// 0x80782c14
extern "C" s32 fn_1_272860(const Vec3* pos, f32 maxDist) {
    for (s32 i = 0; i < Kart::KartObjectManager::spInstance->getCount(); i++) {
        Vec3 d = VEC3_sub(kartMgrReload()->getObject(i)->getPos(), *pos);
        f32 len = EGG::Math<f32>::sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
        if (maxDist > len) {
            return i;
        }
    }
    return -1;
}

// 0x80782cd8
extern "C" s32 fn_1_272924(s32 idx, const Vec3* pos, f32 maxDist) {
    // Keep the branch on the distance test. MWCC folds a direct return into mfcr.
    for (s32 i = 0; i < 1; i++) {
        Vec3 d = VEC3_sub(Kart::KartObjectManager::spInstance->getObject(idx)->getPos(), *pos);
        f32 len = EGG::Math<f32>::sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
        if (maxDist > len) {
            return 1;
        }
    }
    return 0;
}

static inline ScnMdlSimpleView* getScnMdl(const ModelWrapper* self) {
    ScnObjHolder* h = self->holder;
    bool valid = (h->type == 0 || h->type == 1);
    return valid ? h->scnMdl : 0;
}

// 0x80782d74 (0xDCB)
extern "C" __declspec(noinline) void fn_1_2729C0(ModelWrapper* self, u32 nodeId, Vec3* out) {
    EGG::Matrix34f* mtxArr = getScnMdl(self)->worldMtxArray;
    nw4r::g3d::ResMdl resMdl = self->resMdl;
    nw4r::g3d::ResNode node = resMdl.GetResNode(nodeId);
    if (!node.IsValid()) {
        Panic(lbl_1_data_19CE8, 0x53, lbl_1_data_19CC8);
    }
    u32 mtxId = node.IsValid() ? node.ptr()->mtxID : 0;
    const EGG::Matrix34f& mtx = mtxArr[mtxId];
    out->x = mtx.mtx[0][3];
    out->y = mtx.mtx[1][3];
    out->z = mtx.mtx[2][3];
}

// 0x80782e50 (0x124B)
extern "C" void fn_1_272A9C(ModelWrapper* self, u32 nodeId, EGG::Matrix34f* out) {
    EGG::Matrix34f* mtxArr = getScnMdl(self)->worldMtxArray;
    nw4r::g3d::ResMdl resMdl = self->resMdl;
    nw4r::g3d::ResNode node = resMdl.GetResNode(nodeId);
    if (!node.IsValid()) {
        Panic(lbl_1_data_19CE8, 0x53, lbl_1_data_19CC8);
    }
    u32 mtxId = node.IsValid() ? node.ptr()->mtxID : 0;
    out->copyFrom(mtxArr[mtxId]);
}

// 0x80782f74 (0x34B) | Object::GetRaceinfoRandom
extern "C" Util::Random* Object_getRaceinfoRandom() {
    if (spInstance__13MapObjManager->unk_54 != 0) {
        return System::RaceManager::spInstance->random2;
    }
    return System::RaceManager::spInstance->random1;
}

// 0x80782fa8
extern "C" Plane* fn_1_272BF4(Plane* out, const Vec3* a, const Vec3* b) {
    EGG::Math<f32>::sqrt(b->x * b->x + b->y * b->y + b->z * b->z);
    f32 bz;
    f32 by;
    f32 bx;
    bx = b->x;
    by = b->y;
    bz = b->z;
    f32 dot = bx * a->x + by * a->y + bz * a->z;
    out->normal.x = bx;
    out->normal.y = by;
    out->normal.z = bz;
    out->distance = -dot;
    return out;
}

// 0x80783050
extern "C" bool fn_1_272C9C(Plane* out, const Vec3* a, const Vec3* b) {
    EGG::Math<f32>::sqrt(b->x * b->x + b->y * b->y + b->z * b->z);
    f32 bz;
    f32 by;
    f32 bx;
    bx = b->x;
    by = b->y;
    bz = b->z;
    f32 dot = bx * a->x + by * a->y + bz * a->z;
    out->normal.x = bx;
    out->normal.y = by;
    out->normal.z = bz;
    out->distance = -dot;
    return true;
}
