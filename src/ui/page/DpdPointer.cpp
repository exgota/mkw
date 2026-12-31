// The hand cursor that follows a Wii Remote pointing at a menu, and the page that owns one per player.
// Class layout adapted from Pulsar (MIT)

#include <rk_types.h>

#ifdef __MWERKS__
#define CALL_CTOR(ptr, Type) (ptr)->Type::__ct()
#else
inline void* operator new(size_t, void* p) { return p; }
#define CALL_CTOR(ptr, Type) new (ptr) Type()
#endif
#include <stdio.h>
#include <nw4r/math/mathTriangular.hpp>
#include <nw4r/math/mathTypes.hpp>
#include <rvl/mtx/mtx.h>
#include <geo/course/EggEffect.hpp>
#include <host_system/RKSystem.hpp>
#include <host_system/SystemManager.hpp>
#include <system/KPadDirector.hpp>
#include <ui/Page.hpp>
#include <ui/ctrl/Manipulator.hpp>
#include <ui/ctrl/UIControl.hpp>
#include <ui/layout/ControlLoader.hpp>
#include <ui/page/System/DpdPointer.hpp>
#include <ui/section/Section.hpp>
#include <ui/section/SectionMgr.hpp>

namespace nw4r {
namespace math {
MTX34* MTX34RotXYZFIdx(MTX34* out, f32 x, f32 y, f32 z);
} // namespace math
} // namespace nw4r

namespace Effects {
class Mgr {
public:
    static Mgr* sInstance;
};
} // namespace Effects

using nw4r::lyt::Pane;
using nw4r::math::MTX34;
using nw4r::math::VEC2;
using nw4r::math::VEC3;
using nw4r::ut::detail::RuntimeTypeInfo;
using System::KPadDirector;
using System::KPadPlayer;
using System::KPadWiiController;
using System::RKSystem;
using System::SystemManager;
using UI::ControlLoader;
using UI::ControlsManipulatorManager;
using UI::DpdPointerControl;
using UI::LayoutUIControl;
using UI::ManipulatorManager;
using UI::Page;
using UI::Section;
using UI::SectionMgr;
using UI::Pages::DpdPointer;

static inline void setVtable(void* object, void** vtable) {
    *(void***)object = vtable;
}

extern "C" {
RuntimeTypeInfo lbl_1_bss_44D8(&LayoutUIControl::typeInfo); // type info of DpdPointerControl
RuntimeTypeInfo lbl_1_bss_44DC(&Page::typeInfo);            // type info of DpdPointer
extern void* lbl_1_data_5528[];                             // vtable of DpdPointer
extern void* lbl_1_data_5594[];                             // vtable of DpdPointerControl
extern const char lbl_1_data_55D0[];

void __dt__Q22UI15LayoutUIControlFv(LayoutUIControl*, int);
void __ct__Q32UI5Pages10SystemPageFv(void*);
void __dt__Q32UI5Pages10SystemPageFv(void*, int);
void __construct_array(void*, void*, void*, u32, u32);
void __destroy_arr(void*, void*, u32, u32);
EGG::Effect* EffectMgr_getMenuEffectByIdx(Effects::Mgr*, u32); // makes the cursor effect of a player

const char* DpdPointerControl_getTypeName();
DpdPointerControl* DpdPointerControl_dpadpointerControl(DpdPointerControl*);
DpdPointerControl* DpdPointerControl_destroy(DpdPointerControl*, int);
void DpdPointerControl_load(DpdPointerControl*, u32);
}

inline f32 indexToDegrees(f32 index) { return index * 1.40625f; }

inline f32 atan2Degrees(f32 y, f32 x) { return indexToDegrees(nw4r::math::Atan2FIdx(y, x)); }

inline void rotateMatrixZ(MTX34* out, f32 z) {
    nw4r::math::MTX34RotXYZFIdx(out, 0.0f, 0.0f, 0.7111111f * z);
}

inline void scaleMatrix(MTX34* out, const VEC3& scale, const MTX34* in) {
    PSMTXScaleApply(in->mtx, out->mtx, scale.x, scale.y, scale.z);
}

inline void translateMatrix(MTX34* out, const VEC3& translation, const MTX34* in) {
    PSMTXTransApply(in->mtx, out->mtx, translation.x, translation.y, translation.z);
}

template <class T>
inline T* dynamicCastByInfo(T* object, const RuntimeTypeInfo* info) {
    if (object == 0) return 0;
    const RuntimeTypeInfo* type = info;
    if (object && object->GetRuntimeTypeInfo()->IsDerivedFrom(type)) return object;
    return 0;
}

inline DpdPointer* castToDpdPointer(Page* page) {
    return static_cast<DpdPointer*>(dynamicCastByInfo(page, &lbl_1_bss_44DC));
}

/* DpdPointerControl_getTypeName */
extern "C" const char* DpdPointerControl_getTypeName() {
    return "DpdPointerControl";
}

/* DpdPointerControl_dpadpointerControl */
extern "C" DpdPointerControl* DpdPointerControl_dpadpointerControl(DpdPointerControl* self) {
    // neither number is used, but both come first among the constants of the file
    f32 unusedAngle = 0.0f;
    f32 unusedScale = 1.0f;
    CALL_CTOR(self, LayoutUIControl);
    setVtable(self, lbl_1_data_5594);
    self->mIdx = 0;
    return self;
}

/* DpdPointerControl_destroy */
extern "C" DpdPointerControl* DpdPointerControl_destroy(DpdPointerControl* self, int flags) {
    if (self != 0) {
        __dt__Q22UI15LayoutUIControlFv(self, 0);
        if (flags > 0) ::operator delete(self);
    }
    return self;
}

#define ALIGNED __attribute__((aligned(4)))
/* DpdPointerControl_load */
extern "C" void DpdPointerControl_load(DpdPointerControl* self, u32 index) {
    self->mIdx = index;

    static const char variant1[] ALIGNED = "Wii1";
    static const char variant2[] ALIGNED = "Wii2";
    static const char variant3[] ALIGNED = "Wii3";
    static const char variant4[] ALIGNED = "Wii4";
    const char* variants[] = { variant1, variant2, variant3, variant4 };

    static const char loopGroup[] ALIGNED = "Loop";
    static const char loop[] ALIGNED = "Loop";
    static const char indicatorGroup[] ALIGNED = "Indicator";
    static const char indicator1[] ALIGNED = "Wii1";
    static const char indicator2[] ALIGNED = "Wii2";
    static const char indicator3[] ALIGNED = "Wii3";
    static const char indicator4[] ALIGNED = "Wii4";
    static const char playerGroup[] ALIGNED = "Player";
    static const char player1[] ALIGNED = "1P";
    static const char player2[] ALIGNED = "2P";
    static const char player3[] ALIGNED = "3P";
    static const char player4[] ALIGNED = "4P";
    static const char menu[8] ALIGNED = "Menu";
    const char* animations[] = {
        loopGroup, loop, 0,
        indicatorGroup, indicator1, indicator2, indicator3, indicator4, 0,
        playerGroup, player1, player2, player3, player4, menu, 0,
        0
    };

    ControlLoader loader(self);
    if (Section::getSceneId(SectionMgr::sInstance->mCurSection->mSectionId) == 2) {
        loader.load("dpd_pointer", "DpdPointerRace", variants[index], animations);
    } else {
        loader.load("dpd_pointer", "DpdPointer", variants[index], animations);
    }

    self->mAnimator.getAnimationGroupById(0).playAnimationAtFrame(0, 0.0f);
    self->mAnimator.getAnimationGroupById(1).playAnimationAtFrameAndDisable(index, 0.0f);

    self->mPointNull_1 = self->getPaneByName("point_null_1");
    self->mYajirushi = self->getPaneByName("yajirushi");
    self->mYajirushiSha = self->getPaneByName("yajirushi_sha");
    self->mIndicatorNull = self->getPaneByName("indicator_null");

    if (Section::getSceneId(SectionMgr::sInstance->mCurSection->mSectionId) == 2) {
        for (s32 i = 0; i < 15; i++) self->mLocus0x[i] = 0;
        self->mRkCursor = EffectMgr_getMenuEffectByIdx(Effects::Mgr::sInstance, index);
    } else {
        self->mLocusRoot = self->getPaneByName("locus_root");
        for (s32 i = 0; i < 15; i++) {
            char name[15];
            snprintf(name, sizeof(name), "locus%02d", i);
            self->mLocus0x[i] = self->getPaneByName(name);
        }
        self->mRkCursor = 0;
    }

    VEC2 scale(SectionMgr::sInstance->mCurSection->mPointerScale.x, 1.0f);
    self->mPointNull_1->SetScale(scale);
    if (self->mLocusRoot != 0) self->mLocusRoot->SetScale(scale);

    self->mParentPage = castToDpdPointer(self->getGroup()->getPage());
}

/* DpdPointerControl_initSelf */
extern "C" void DpdPointerControl_initSelf(DpdPointerControl* self) {
    self->mAnimator.getAnimationGroupById(2).playAnimationAtFrameAndDisable(4, 0.0f);
    self->mPointNull_1->SetVisible(false);
    if (self->mLocusRoot != 0) {
        for (s32 i = 0; i < 15; i++) self->mLocus0x[i]->SetVisible(false);
    }
}

static inline void setPaneVisible(Pane* dst, bool visible) {
    dst->mFlag &= 0xfe;
    dst->mFlag |= visible;
}

/* DpdPointerControl_onUpdate */
extern "C" void DpdPointerControl_onUpdate(DpdPointerControl* self) {
    if (self->mLocusRoot != 0) {
        for (s32 i = 14; i > 0; i--) {
            Pane* dst = self->mLocus0x[i];
            setPaneVisible(dst, self->mLocus0x[i - 1]->IsVisible());
            self->mLocus0x[i]->SetTranslate(self->mLocus0x[i - 1]->mTranslate);
            self->mLocus0x[i]->SetRotate(self->mLocus0x[i - 1]->mRotate);
            self->mLocus0x[i]->mAlpha = self->mLocus0x[i - 1]->mAlpha;
        }
    }

    ManipulatorManager* manager = self->mParentPage->mManipulatorManager;
    if (manager != 0) {
        KPadWiiController* controller = &KPadDirector::spInstance->mWiiControllers[self->mIdx];
        if (controller->mIsConnected && controller->mUIInputState.mFlags_1 &&
            (controller->getControlSource() == System::CONTROL_SOURCE_CORE ||
             controller->getControlSource() == System::CONTROL_SOURCE_FREESTYLE)) {
            self->mPointNull_1->SetVisible(true);
            Section* section = SectionMgr::sInstance->mCurSection;
            self->mPosition.x = 0.5f * section->mPointerTranslationBoxSize.x * controller->mUIInputState.mPointerPos.x;
            self->mPosition.y = -0.5f * section->mPointerTranslationBoxSize.y * controller->mUIInputState.mPointerPos.y;
            self->mAngle = atan2Degrees(-controller->mUIInputState.mPointerHorizontal.y,
                                        controller->mUIInputState.mPointerHorizontal.x);

            self->mPointNull_1->SetTranslate(VEC3(self->mPosition.x, self->mPosition.y, Section::sNearZ));
            VEC3 rotation(0.0f, 0.0f, self->mAngle);
            self->mYajirushi->SetRotate(rotation);
            self->mYajirushiSha->SetRotate(rotation);
            self->mIndicatorNull->SetRotate(VEC3(0.0f, 0.0f, -self->mAngle));

            if (self->mLocusRoot != 0) {
                self->mLocus0x[0]->SetVisible(true);
                f32 layoutScale = SectionMgr::sInstance->mCurSection->mPointerScale.y;
                self->mLocus0x[0]->SetTranslate(VEC3(self->mPosition.x * layoutScale, self->mPosition.y, Section::sNearZ));
                self->mLocus0x[0]->SetRotate(rotation);
            }

            s32 player = -1;
            for (s32 i = 0; i <= 3; i++) {
                const KPadPlayer* holder = ManipulatorManager::getPad(i);
                if (holder != 0 && holder->mController2 == controller) {
                    player = i;
                    break;
                }
            }
            const KPadPlayer* anyHolder = ManipulatorManager::getPad(4);
            bool isAnyPlayer = false;
            if (anyHolder != 0 && anyHolder->mController2 == controller) isAnyPlayer = true;

            bool isOnButton = false;
            ControlsManipulatorManager* ctrlMgr = UI::castPage<ControlsManipulatorManager>(manager);
            if (ctrlMgr != 0) {
                if (player != -1) isOnButton |= ctrlMgr->isPointerUsed(player);
                if (isAnyPlayer) isOnButton |= ctrlMgr->isPointerUsed(4);
            }

            self->mPointNull_1->SetAlpha(isOnButton ? 255 : 64);
            if (self->mLocusRoot != 0) self->mLocus0x[0]->SetAlpha(isOnButton ? 255 : 64);

            s32 color;
            switch (player) {
                case 0: color = 0; break;
                case 1: color = 1; break;
                case 2: color = 2; break;
                case 3: color = 3; break;
                default: color = 4; break;
            }
            self->mAnimator.getAnimationGroupById(2).playAnimationAtFrameAndDisable(color, 0.0f);

            if (self->mRkCursor != 0 && isOnButton) {
                static const u8 colors[5][3] = {
                    { 0xe6, 0xdc, 0x00 }, { 0x32, 0x7a, 0xff }, { 0xdc, 0x00, 0x00 }, { 0x00, 0xdc, 0x00 }, { 0xff, 0xff, 0xff }
                };
                self->mRkCursor->setColor(colors[color][0], colors[color][1], colors[color][2], 0xff);
                self->mRkCursor->create();
            }
        } else {
            self->mPointNull_1->SetVisible(false);
            if (self->mLocusRoot != 0) self->mLocus0x[0]->SetVisible(false);
            if (self->mRkCursor != 0) self->mRkCursor->fade();
        }
    } else {
        self->mPointNull_1->SetVisible(false);
        if (self->mLocusRoot != 0) self->mLocus0x[0]->SetVisible(false);
        if (self->mRkCursor != 0) self->mRkCursor->fade();
    }

    if (self->mRkCursor != 0) {
        MTX34 matrix;
        rotateMatrixZ(&matrix, self->mAngle);
        if (RKSystem::spInstance->mSceneMgr->getCurrentSceneID() != 2 && SystemManager::sInstance->mAspectRatio == 1) {
            VEC3 scale(Section::sWideScaleX, 1.0f, 1.0f);
            scaleMatrix(&matrix, scale, &matrix);
        }
        VEC3 translation(self->mPosition.x, self->mPosition.y, Section::sNearZ - 0.5f);
        translateMatrix(&matrix, translation, &matrix);
        self->mRkCursor->setMtx(&matrix);
        self->mRkCursor->calc();
    }
}

/* __ct__Q32UI5Pages10DpdPointerFv */
extern "C" DpdPointer* __ct__Q32UI5Pages10DpdPointerFv(DpdPointer* self) {
    __ct__Q32UI5Pages10SystemPageFv(self);
    setVtable(self, lbl_1_data_5528);
    __construct_array(self->mControls, (void*)DpdPointerControl_dpadpointerControl, (void*)DpdPointerControl_destroy, sizeof(DpdPointerControl), 4);
    self->mManipulatorManager = 0;
    return self;
}

/* DpdPointerPage_destroy */
extern "C" DpdPointer* DpdPointerPage_destroy(DpdPointer* self, int flags) {
    if (self != 0) {
        __destroy_arr(self->mControls, (void*)DpdPointerControl_destroy, sizeof(DpdPointerControl), 4);
        __dt__Q32UI5Pages10SystemPageFv(self, 0);
        if (flags > 0) ::operator delete(self);
    }
    return self;
}

/* DpdPointerPage_onInit */
extern "C" void DpdPointerPage_onInit(DpdPointer* self) {
    self->initControlGroup(4);
    // the first player's pointer is drawn last, on top of the others
    for (s32 i = 0; i < 4; i++) {
        self->addControl(i, &self->mControls[3 - i], 0);
    }
    for (s32 i = 0; i < 4; i++) {
        DpdPointerControl_load(&self->mControls[i], i);
    }
}

/* DpdPointerPage_onActivate */
extern "C" void DpdPointerPage_onActivate(DpdPointer* self) {
    self->mManipulatorManager = 0;
}

/* DpdPointerPage_beforeControlUpdate */
extern "C" void DpdPointerPage_beforeControlUpdate(DpdPointer* self) {
    self->mManipulatorManager = 0;
    Section* section = SectionMgr::sInstance->mCurSection;
    if (!section->unk_0x38D) {
        Page* page = section->getTopLayerPage();
        if (page != 0) {
            ManipulatorManager* manager = page->mManipulatorManager;
            if (manager->unk_0xe != 0) self->mManipulatorManager = manager;
        }
    }
}

/* DpdPointerPage_checkForConditions */
extern "C" int DpdPointerPage_checkForConditions() { return 1; }
/* addPageLayer__Q32UI5Pages10SystemPageFQ22UI6PageIdUl */
extern "C" int addPageLayer__Q32UI5Pages10SystemPageFQ22UI6PageIdUl() { return 0; }
/* changeSectionByReinit__Q32UI5Pages10SystemPageFQ22UI9SectionIdlf */
extern "C" void changeSectionByReinit__Q32UI5Pages10SystemPageFQ22UI9SectionIdlf() {}
/* changeSectionBySceneChange__Q32UI5Pages10SystemPageFQ22UI9SectionIdlf */
extern "C" void changeSectionBySceneChange__Q32UI5Pages10SystemPageFQ22UI9SectionIdlf() {}
/* isVisible__Q32UI5Pages10SystemPageFv */
extern "C" int isVisible__Q32UI5Pages10SystemPageFv() { return 0; }

/* DpdPointer_getName */
extern "C" const char* DpdPointer_getName() { return lbl_1_data_55D0; }

/* DpdPointerPage_GetRuntimeTypeInfo */
extern "C" void* DpdPointerPage_GetRuntimeTypeInfo() { return &lbl_1_bss_44DC; }

/* DpdPointerControl_GetRuntimeTypeInfo */
extern "C" void* DpdPointerControl_GetRuntimeTypeInfo() { return &lbl_1_bss_44D8; }

extern "C" {
// Base virtuals referenced by manual vtables below.
void afterControlUpdate__Q22UI4PageFv(...);
void afterEntranceAnimations__Q22UI4PageFv(...);
void afterExitAnimations__Q22UI4PageFv(...);
void beforeEntranceAnimations__Q22UI4PageFv(...);
void beforeExitAnimations__Q22UI4PageFv(...);
void draw__Q22UI15LayoutUIControlFi(...);
void getNextPage__Q22UI4PageCFv(...);
void init__Q22UI15LayoutUIControlFv(...);
void isDVDEnabled__Q22UI4PageFv(...);
void isHomeMenuWorking__Q22UI4PageCFv(...);
void loadLayout__Q22UI15LayoutUIControlFPCcPCc(...);
void onDeactivate__Q22UI4PageFv(...);
void onDispose__Q22UI4PageFv(...);
void onPlayAnimSound__Q22UI9UIControlFUlUl(...);
void onResume__Q22UI4PageFv(...);
void onSectionChange__Q22UI4PageFv(...);
void onUpdate__Q22UI4PageFv(...);
void setPositionAnim__Q22UI9UIControlFRQ22UI7Elementf(...);
void update__Q22UI15LayoutUIControlFv(...);
void vf30__Q22UI15LayoutUIControlFv(...);
void vf34__Q22UI9UIControlFv(...);
void vf5C__Q22UI4PageFv(...);

void* lbl_1_data_5528[27] = {
    0,
    0,
    (void*)DpdPointerPage_destroy,
    (void*)DpdPointer_getName,
    (void*)getNextPage__Q22UI4PageCFv,
    (void*)isHomeMenuWorking__Q22UI4PageCFv,
    (void*)isDVDEnabled__Q22UI4PageFv,
    (void*)changeSectionBySceneChange__Q32UI5Pages10SystemPageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q32UI5Pages10SystemPageFQ22UI9SectionIdlf,
    (void*)addPageLayer__Q32UI5Pages10SystemPageFQ22UI6PageIdUl,
    (void*)DpdPointerPage_onInit,
    (void*)onDispose__Q22UI4PageFv,
    (void*)DpdPointerPage_onActivate,
    (void*)onDeactivate__Q22UI4PageFv,
    (void*)beforeEntranceAnimations__Q22UI4PageFv,
    (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q22UI4PageFv,
    (void*)afterExitAnimations__Q22UI4PageFv,
    (void*)DpdPointerPage_beforeControlUpdate,
    (void*)afterControlUpdate__Q22UI4PageFv,
    (void*)onUpdate__Q22UI4PageFv,
    (void*)onResume__Q22UI4PageFv,
    (void*)onSectionChange__Q22UI4PageFv,
    (void*)vf5C__Q22UI4PageFv,
    (void*)DpdPointerPage_GetRuntimeTypeInfo,
    (void*)DpdPointerPage_checkForConditions,
    (void*)isVisible__Q32UI5Pages10SystemPageFv,
};

void* lbl_1_data_5594[15] = {
    0,
    0,
    (void*)DpdPointerControl_destroy,
    (void*)init__Q22UI15LayoutUIControlFv,
    (void*)update__Q22UI15LayoutUIControlFv,
    (void*)draw__Q22UI15LayoutUIControlFi,
    (void*)DpdPointerControl_initSelf,
    (void*)DpdPointerControl_onUpdate,
    (void*)setPositionAnim__Q22UI9UIControlFRQ22UI7Elementf,
    (void*)onPlayAnimSound__Q22UI9UIControlFUlUl,
    (void*)DpdPointerControl_GetRuntimeTypeInfo,
    (void*)DpdPointerControl_getTypeName,
    (void*)vf30__Q22UI15LayoutUIControlFv,
    (void*)vf34__Q22UI9UIControlFv,
    (void*)loadLayout__Q22UI15LayoutUIControlFPCcPCc,
};
__declspec(section ".data") const char lbl_1_data_55D0[18] = "system_DpdPointer";
}
