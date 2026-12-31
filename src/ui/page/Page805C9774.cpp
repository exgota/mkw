#include <rk_types.h>
#include <ui/Page.hpp>
#include <ui/ctrl/Manipulator.hpp>
#include <ui/page/Other/EmptyPage.hpp>

using UI::ManipulatorManager;
using UI::Page;
using UI::Pages::Empty;

#ifdef __MWERKS__
#pragma use_simple_stdpnew on
#endif
inline void* operator new(size_t, void* p) { return p; }

static inline void setVtable(void* object, void** vtable) {
    *(void***)object = vtable;
}

extern "C" {
void __dt__Q22UI4PageFv(Page*, int);
extern void* lbl_1_data_55E8[];

Empty* __ct__Q32UI5Pages5EmptyFv(Empty* self) {
    new (static_cast<Page*>(self)) Page();
    setVtable(self, lbl_1_data_55E8);
    new (&self->mManipulatorManager) ManipulatorManager();
    return self;
}

Empty* EmptyPage_destroy(Empty* self, int flag) {
    if (self != 0) {
        self->mManipulatorManager.ManipulatorManager::~ManipulatorManager();
        __dt__Q22UI4PageFv(self, 0);
        if (flag > 0) ::operator delete(self);
    }
    return self;
}

void EmptyPage_onInit(Empty* self) {
    self->initControlGroup(0);
    self->mManipulatorManager.init(0, false);
    self->setManipulatorManager(&self->mManipulatorManager);
    self->setTransitionSound(0, 0);
}

void onActivate__Q22UI4PageFv(Page* self) {
}

void EmptyPage_beforeExitAnimations(Empty* self) {
    self->endExitState();
}

void EmptyPage_beforeEntranceAnimations(Empty* self) {
    self->endState();
}

// Base virtuals referenced by manual vtable below.
void GetRuntimeTypeInfo__Q22UI4PageCFv(...);
void addPageLayer__Q22UI4PageFQ22UI6PageIdUl(...);
void afterControlUpdate__Q22UI4PageFv(...);
void afterEntranceAnimations__Q22UI4PageFv(...);
void afterExitAnimations__Q22UI4PageFv(...);
void beforeControlUpdate__Q22UI4PageFv(...);
void changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf(...);
void changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf(...);
void getNextPage__Q22UI4PageCFv(...);
void getTypeName__Q22UI4PageCFv(...);
void isDVDEnabled__Q22UI4PageFv(...);
void isHomeMenuWorking__Q22UI4PageCFv(...);
void onDeactivate__Q22UI4PageFv(...);
void onDispose__Q22UI4PageFv(...);
void onResume__Q22UI4PageFv(...);
void onSectionChange__Q22UI4PageFv(...);
void onUpdate__Q22UI4PageFv(...);
void vf5C__Q22UI4PageFv(...);

void* lbl_1_data_55E8[26] = {
    0,
    0,
    (void*)EmptyPage_destroy,
    (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q22UI4PageCFv,
    (void*)isHomeMenuWorking__Q22UI4PageCFv,
    (void*)isDVDEnabled__Q22UI4PageFv,
    (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl,
    (void*)EmptyPage_onInit,
    (void*)onDispose__Q22UI4PageFv,
    (void*)onActivate__Q22UI4PageFv,
    (void*)onDeactivate__Q22UI4PageFv,
    (void*)EmptyPage_beforeEntranceAnimations,
    (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)EmptyPage_beforeExitAnimations,
    (void*)afterExitAnimations__Q22UI4PageFv,
    (void*)beforeControlUpdate__Q22UI4PageFv,
    (void*)afterControlUpdate__Q22UI4PageFv,
    (void*)onUpdate__Q22UI4PageFv,
    (void*)onResume__Q22UI4PageFv,
    (void*)onSectionChange__Q22UI4PageFv,
    (void*)vf5C__Q22UI4PageFv,
    (void*)GetRuntimeTypeInfo__Q22UI4PageCFv,
    0,
};
}
