#include <nw4r/ef.h>
#include <nw4r/ut.h>

#include <revolution/MTX.h>
#include <revolution/OS.h>

namespace {

NW4R_LIB_VERSION(EF, "Mar  8 2008", "20:58:16", "0x4201_127");

} // namespace

namespace nw4r {
namespace ef {

static DrawOrder gBasicDrawOrder;
static DrawStrategyBuilder gBasicDrawStrategyBuilder;
static EmitFormBuilder gBasicEmitFormBuilder;

extern "C" {
DrawInfo lbl_802AB448;
}

BOOL EffectSystem::mDisplayVersion = FALSE;
EffectSystem EffectSystem::instance;

EffectSystem::EffectSystem() {
    if (!mDisplayVersion) {
        mDisplayVersion = TRUE;
        OSRegisterVersion(NW4R_EF_Version_);
    }

    mMemoryManager = NULL;
    mMaxGroupID = 0;
    mXFFlushSafe = false;
}

EffectSystem::~EffectSystem() {
    for (u32 i = 0; i < mMaxGroupID; i++) {
        RetireEffectAll(i);
    }
}

EffectSystem* EffectSystem::GetInstance() {
    return &instance;
}

bool EffectSystem::Initialize(u32 maxGroupID) {
    mMaxGroupID = maxGroupID;

    mActivityList =
        new (mMemoryManager->AllocHeap(mMaxGroupID * sizeof(ActivityList) + 32))
            ActivityList[mMaxGroupID];

    for (int i = 0; i < mMaxGroupID; i++) {
        mActivityList[i].SetOffset(offsetof(Effect, mActivityLink));
        mActivityList[i].Initialize();
    }

    mRandom.Srand(0);

    mDrawOrderFunc = &gBasicDrawOrder;
    mDrawStrategyBuilder = &gBasicDrawStrategyBuilder;
    mEmitFormBuilder = &gBasicEmitFormBuilder;

    return true;
}

bool EffectSystem::Closing(Effect* pEffect) {
    mActivityList[pEffect->mGroupID].ToClosing(pEffect);
    pEffect->mLifeStatus = ReferencedObject::NW4R_EF_LS_CLOSING;

    return true;
}

Effect* EffectSystem::CreateEffect(const char* pName, u32 groupID,
                                   u16 calcRemain) {
    EmitterResource* pResource =
        Resource::GetInstance()->_FindEmitter(pName, NULL);
    return CreateEffect(pResource, groupID, calcRemain);
}

Effect* EffectSystem::CreateEffect(EmitterResource* pResource, u32 groupID,
                                   u16 calcRemain) {
    if (pResource == NULL) {
        return NULL;
    }

    if (!(pResource->GetEmitterDesc()->commonFlag & 0x40000000)) {
        return NULL;
    }

    Effect* pEffect = GetMemoryManager()->AllocEffect();
    if (pEffect == NULL) {
        return NULL;
    }

    if (!pEffect->Initialize(this, pResource, calcRemain)) {
        GetMemoryManager()->FreeEffect(pEffect);
        return NULL;
    }

    pEffect->mGroupID = groupID;

    mActivityList[groupID].ToActive(pEffect);
    pEffect->mLifeStatus = ReferencedObject::NW4R_EF_LS_ACTIVE;

    mActivityList[groupID].ToWait(pEffect);
    pEffect->mLifeStatus = ReferencedObject::NW4R_EF_LS_WAIT;

    return pEffect;
}

u32 EffectSystem::RetireEffect(Effect* pEffect) {
    if (pEffect->mLifeStatus != ReferencedObject::NW4R_EF_LS_ACTIVE) {
        return 0;
    }

    mActivityList[pEffect->mGroupID].ToWait(pEffect);
    pEffect->Destroy();
    return 1;
}

u32 EffectSystem::RetireEffectAll(u32 groupID) {
    u32 num = 0;
    void* pArray[NW4R_EF_MAX_EFFECT];

    u16 size = UtlistToArray(&mActivityList[groupID].mActiveList, pArray,
                             UtlistSize(&mActivityList[groupID].mActiveList));

    for (u16 i = 0; i < size; i++) {
        Effect* pEffect = static_cast<Effect*>(pArray[i]);

        if (pEffect->mLifeStatus == ReferencedObject::NW4R_EF_LS_ACTIVE) {
            num += RetireEffect(pEffect);
        }
    }

    return num;
}

u32 EffectSystem::RetireEmitterAll(u32 groupID) {
    u32 num = 0;
    void* pArray[NW4R_EF_MAX_EFFECT];

    u16 size = UtlistToArray(&mActivityList[groupID].mActiveList, pArray,
                             UtlistSize(&mActivityList[groupID].mActiveList));

    for (u16 i = 0; i < size; i++) {
        Effect* pEffect = static_cast<Effect*>(pArray[i]);
        num += pEffect->RetireEmitterAll();
    }

    return num;
}

u32 EffectSystem::RetireParticleAll(u32 groupID) {
    u32 num = 0;
    void* pArray[NW4R_EF_MAX_EFFECT];

    u16 size = UtlistToArray(&mActivityList[groupID].mActiveList, pArray,
                             UtlistSize(&mActivityList[groupID].mActiveList));

    for (u16 i = 0; i < size; i++) {
        Effect* pEffect = static_cast<Effect*>(pArray[i]);
        num += pEffect->RetireParticleAll();
    }

    return num;
}

void EffectSystem::Draw(const DrawInfo& rInfo, u32 groupID) {
    NW4R_UT_LIST_FOREACH (Effect, it, mActivityList[groupID].mActiveList,
                          { it->Draw(rInfo); });
}

void EffectSystem::SetProcessCamera(const math::VEC3& rPos,
                                    const math::MTX34& rMtx, f32 near,
                                    f32 far) {
    mProcessCameraPos = rPos;
    PSMTXCopy(rMtx, mProcessCameraMtx);
    mProcessCameraNear = near;
    mProcessCameraFar = far;
}

#pragma dont_inline on
static void SwapEffectNode_(ut::List* pList, Effect* pA, Effect* pB) {
    void* pPrev = pA->mActivityLink.prevObject;
    void* pNext = pB->mActivityLink.nextObject;

    if (pPrev == NULL) {
        pList->headObject = pB;
    } else {
        static_cast<Effect*>(pPrev)->mActivityLink.nextObject = pB;
    }

    pB->mActivityLink.prevObject = pPrev;
    pB->mActivityLink.nextObject = pA;
    pA->mActivityLink.prevObject = pB;
    pA->mActivityLink.nextObject = pNext;

    if (pNext == NULL) {
        pList->tailObject = pA;
    } else {
        static_cast<Effect*>(pNext)->mActivityLink.prevObject = pA;
    }
}
#pragma dont_inline reset

extern "C" void EffectSystem_SortEffect(EffectSystem* pSys,
                            bool (*pComp)(const Effect*, const Effect*),
                            u32 groupID) {
    ut::List* pList = &pSys->mActivityList[groupID].mActiveList;
    u16 count = ut::List_GetSize(pList);
    u16 left, right, i;
    u32 iter;
    Effect* pStart;
    u16 lastSwap;
    Effect* pLeft;
    Effect* pRight;
    if (count <= 1) {
        return;
    }

    left = 0;
    right = count - 1;
    pStart = NULL;

    for (iter = 0; iter < 0xFFFF; iter++) {
        lastSwap = left;
        if (pStart == NULL) {
            pStart = static_cast<Effect*>(ut::List_GetNext(pList, NULL));
        }

        pLeft = pStart;
        for (i = left; i < right; i++) {
            pRight = static_cast<Effect*>(ut::List_GetNext(pList, pLeft));
            if (pComp(pRight, pLeft)) {
                SwapEffectNode_(pList, pLeft, pRight);
                lastSwap = i;
                pStart = pRight;
            } else {
                pLeft = pRight;
            }
        }

        right = lastSwap;
        if (right == left) {
            break;
        }

        pRight = pStart;
        for (i = right; i > left; i--) {
            pLeft = static_cast<Effect*>(ut::List_GetPrev(pList, pRight));
            if (pComp(pRight, pLeft)) {
                SwapEffectNode_(pList, pLeft, pRight);
                lastSwap = i;
                pStart = pLeft;
            } else {
                pRight = pLeft;
            }
        }

        left = lastSwap;
        if (left == right) {
            break;
        }
    }
}

extern "C" bool nw4r_SortEffectOperatorZ(const Effect* pA, const Effect* pB) {
    const math::MTX34& rView = *lbl_802AB448.GetViewMtx();

    f32 zA = rView._20 * pA->GetRootMtx()->_03 +
             rView._21 * pA->GetRootMtx()->_13 +
             rView._22 * pA->GetRootMtx()->_23 + rView._23;
    f32 zB = rView._20 * pB->GetRootMtx()->_03 +
             rView._21 * pB->GetRootMtx()->_13 +
             rView._22 * pB->GetRootMtx()->_23 + rView._23;

    if (zA == zB) {
        return false;
    }

    bool res;
    if (zA < 0.0f) {
        if (zB < 0.0f) {
            res = zA < zB;
        } else {
            res = true;
        }
    } else if (zB < 0.0f) {
        res = false;
    } else {
        res = zA > zB;
    }

    const math::MTX34& rProj = *lbl_802AB448.GetProjMtx();
    if (rProj._02 == 0.0f) {
        if (rProj._23 < 0.0f) {
            res = !res;
        }
    } else {
        if (rProj._22 > 0.0f) {
            res = !res;
        }
    }

    return res;
}

} // namespace ef
} // namespace nw4r
