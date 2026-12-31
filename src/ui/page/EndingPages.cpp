// UI::Pages::YesNo::prepareButton by its real name
namespace UI {
class PushButton;
template <typename R, typename A, typename B> class PtmfHolderBase_2A;
namespace Text {
struct Info;
}
namespace Pages {
class YesNo {
public:
    void prepareButton(unsigned long button, unsigned long message, Text::Info* text, unsigned long direction, PtmfHolderBase_2A<void, long, PushButton&>* onClick);
};
} // namespace Pages
} // namespace UI
static inline void fn_1_142250(void* page, unsigned long button, unsigned long message, const void* text, unsigned long direction, const void* onClick) {
    ((UI::Pages::YesNo*)page)->prepareButton(button, message, (UI::Text::Info*)text, direction, (UI::PtmfHolderBase_2A<void, long, UI::PushButton&>*)onClick);
}

// The staff roll, the movie in the background of it and the picture that thanks the player afterwards.
// Class layouts adapted from Pulsar (MIT)
#include <system/RaceConfig.hpp>
#include <ui/RuntimeTypeInfo.hpp>

struct TextInfo {
    s32 numbers[9];
    s32 messageIds[2]; // 0x24
    u8 pad2C[0x98];
    inline TextInfo();
};

struct Page {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20();
    virtual Page* addPageLayer(s32 pageId, s32 animationDirection); // 0x24
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4C(); virtual void v50(); virtual void v54();
    virtual void v58(); virtual void v5C();
    virtual const RuntimeTypeInfo* getRuntimeTypeInfo() const; // 0x60
    virtual void reset();                                      // 0x64
    virtual void setMessage(s32 messageId, const TextInfo* info); // 0x68

    s32 id;
    s32 pageState; // 0x08
    u8 pad0C[0x14];
    s32 frame; // 0x20
    u8 pad24[0x20];
};

struct ManipulatorManager {
    virtual void v08();
    virtual void v0C();
    virtual void init(s32 playerFlags, bool isDistanceIgnored); // 0x10
};

// a pointer to a member function, as the compiler stores it
struct MemberFunction {
    s32 thisOffset;
    s32 vtableOffset;
    void* function;
};

struct Handler {
    void* vtable;
    void* owner;
    MemberFunction method;
    inline void set(void* handlerVtable, void* page, MemberFunction function);
};

struct Scale2f {
    f32 x, y;
    Scale2f(f32 x_, f32 y_) : x(x_), y(y_) {}
    Scale2f& operator=(const Scale2f& other) { x = other.x; y = other.y; return *this; }
};

struct Pane {
    u8 pad00[0x44];
    Scale2f scale;
    void setScale(const Scale2f& value) { scale = value; }
};

struct AnimationGroup {
    u8 pad00[0x38];
    s32 currentAnimation; // 0x38
};

struct StaffRollControl {
    void* vtable;
    u8 pad04[0x94];
    u8 animator[0x10]; // 0x98
    u8 layout[0xcc];   // 0xa8
};

// a job title and the names below it
struct StaffRollText {
    StaffRollControl title;
    StaffRollControl name; // 0x174
};

struct EndingMovieControl {
    void* vtable;
    u8 pad04[0x94];
    u8 animator[0x10]; // 0x98
    u8 layout[0xcc];   // 0xa8
};

struct StaffRollMessages {
    u16 title;
    u16 name;
};

struct StaffRollEntry {
    StaffRollMessages texts[3]; // center, top and bottom
    u16 firstFrame;
    u16 lastFrame;
};

struct StaffRoll : Page {
    Handler onClick;              // 0x44
    u8 manipulatorManager[0x144]; // 0x58
    StaffRollText texts[3];       // 0x19c, center, top and bottom
    const StaffRollEntry* entries; // 0xa54
    s32 entryCount;                // 0xa58
    s32 duration;                  // 0xa5c
    s32 entry;                     // 0xa60
    bool isHidden;                 // 0xa64
    bool isSkipped;                // 0xa65
    bool hasStartedLate;           // 0xa66
};

struct EndingMovie : Page {
    Handler onMoviePrepared;        // 0x44
    u8 manipulatorManager[0x10];    // 0x58
    EndingMovieControl controls[2]; // 0x68, top left and bottom right
    s32 firstFrame;                 // 0x350, -1 until the movie plays
};

struct CreditsCongrats : Page {
    Handler onClick;              // 0x44
    u8 manipulatorManager[0x144]; // 0x58
    u8 background[0x174];         // 0x19c
    s32 state;                    // 0x310
    bool isClicked;               // 0x314
    u8 pad315[3];
    void* encoderBuffer; // 0x318
    void* mailBuffer;    // 0x31c
    void** encoder;      // 0x320
    void* picture;       // 0x324
    u32 pictureSize;     // 0x328
    u8 model[0x18c];     // 0x32c, the player's Mii
    u8 printer[0x38];    // 0x4b8, writes the text with the player's name
    u16 message[0x400];  // 0x4f0
};

struct YesNoPage : Page {
    u8 pad44[0x22c];
    s32 choice; // 0x270
};

struct Section {
    s32 id;
    u8 pad004[0xf8];
    Page* staffRoll; // 0xfc
    u8 pad100[0x44];
    Page* waitPage; // 0x144
    u8 pad148[4];
    Page* messagePage; // 0x14c
    u8 pad150[4];
    Page* yesNoPage; // 0x154
    u8 pad158[0x2a8];
    void* moviePlayer; // 0x400
};

struct SaveGhostManager {
    u8 pad00[0x14];
    bool isSavingDisabled; // 0x14
};

struct SectionMgr {
    Section* section;
    u8 pad04[0x2c];
    s32 sceneChange; // 0x30
    u8 pad34[0x5c];
    SaveGhostManager* saveGhostManager; // 0x90
};

struct UnlockFlags {
    u32 flags[2];
};

struct License {
    u8 pad0000[0x8ff8];
    UnlockFlags unlockFlags; // 0x8ff8
    u8 pad9000[0x3f0];
};

struct SaveDataManager {
    u8 pad00[0x36];
    short currentLicense; // 0x36
    License licenses[4];  // 0x38

    License* getLicense(u8 index) { return &licenses[index]; }
    License* getCurrentLicense() { return currentLicense >= 0 ? getLicense(currentLicense) : 0; }
};

struct GameScene {
    u8 pad000[0xc98];
    void* heap; // 0xc98
};

struct FadeState {
    virtual void v08();
    virtual s32 getState(); // 0x0c
    bool isFading() { return getState() != 1; }
};

struct Display {
    u8 pad00[0x24];
    FadeState* fader;
};

struct RKSystem {
    u8 pad00[0x54];
    Display* display;
};

struct CapturedScreen {
    u8 pad00[4];
    struct Texture {
        u8 pad00[0xc];
        void* pixels;
    }* texture;
};

namespace UI {
class LayoutUIControl;
class ControlLoader {
public:
    ControlLoader(LayoutUIControl* control);
    ~ControlLoader();
    void load(const char* folder, const char* layout, const char* variant, const char** animations);

private:
    unsigned long long mData[5];
};
}

extern "C" {
extern SectionMgr* sInstance__Q22UI10SectionMgr;
extern SaveDataManager* spInstance__Q26System15SaveDataManager;
extern RKSystem* spInstance__Q26System8RKSystem;
extern void* ptr_Nwc24Manager__6System;
extern u32 sStateFlags__Q26System9GameScene;             // flags of the screen capture
extern CapturedScreen* lbl_1_bss_4198;
extern RuntimeTypeInfo typeInfo__Q32UI5Pages10AutoEnding; // type info of the wait page
extern RuntimeTypeInfo typeInfo__Q22UI4Page;
extern RuntimeTypeInfo typeInfo__Q22UI15LayoutUIControl;
RuntimeTypeInfo lbl_1_bss_44E8(&typeInfo__Q22UI15LayoutUIControl); // type info of StaffRollControl
RuntimeTypeInfo lbl_1_bss_44EC(&typeInfo__Q22UI4Page); // type info of StaffRoll
RuntimeTypeInfo lbl_1_bss_44F0(&typeInfo__Q22UI15LayoutUIControl); // type info of EndingMovieControl
RuntimeTypeInfo lbl_1_bss_44F4(&typeInfo__Q22UI4Page); // type info of EndingMovie
RuntimeTypeInfo lbl_1_bss_44F8(&typeInfo__Q22UI4Page); // type info of CreditsCongrats
extern RuntimeTypeInfo typeInfo__Q32UI5Pages10MessageBox; // type info of the message page
extern RuntimeTypeInfo typeInfo__Q32UI5Pages9YesNoFull; // type info of YesNoPage

void* __ct__Q22UI4PageFv(void*);
void __dt__Q22UI4PageFv(void*, int);
void* __nw__FUl(u32);
void* __nwa__FUlPQ23EGG4Heapi(u32, void*, s32);
void __dl__FPv(void*);
void __dla__FPv(void*);
void __construct_array(void*, void*, void*, u32, u32);
void __destroy_arr(void*, void*, u32, u32);
void setManipulatorManager__Q22UI4PageFPQ22UI18ManipulatorManager(void*, void*);
void initControlGroup__Q22UI4PageFl(void*, s32);
void addControl__Q22UI4PageFlPQ22UI9UIControlUl(void*, s32, void*, u32);
void setTransitionSound__Q22UI4PageFUlUl(void*, u32, u32);
void playSound__Q22UI4PageFUlUl(void*, u32, s32);
void endState__Q22UI4PageFv(void*);
void endExitState__Q22UI4PageFv(void*);
void __ct__Q22UI18ManipulatorManagerFv(void*);
void __dt__Q22UI18ManipulatorManagerFv(void*, int);
void updatePlayerBitfield2__Q22UI18ManipulatorManagerFUl(void*, u32); // sets which players can press
void __ct__Q22UI22PageManipulatorManagerFv(void*);
void __dt__Q22UI22PageManipulatorManagerFv(void*, int);
void PageInputManager_setHandler(void*, s32, void*, s32);
void __ct__Q22UI15LayoutUIControlFv(void*);
void __dt__Q22UI15LayoutUIControlFv(void*, int);
void setMessage__Q22UI15LayoutUIControlFUlPCQ32UI4Text4Info(void*, u32, const TextInfo*);
void resetMsg__Q22UI15LayoutUIControlFv(void*);
Pane* getPaneByName__Q22UI10BaseLayoutCFPCc(void*, const char*);
AnimationGroup* getAnimationGroupById__Q22UI10UIAnimatorFUl(void*, u32);
AnimationGroup* getAnimationGroupById__Q22UI10UIAnimatorCFUl(void*, u32);
void playAnimationAtFrame__Q22UI14AnimationGroupFUlf(AnimationGroup*, u32, f32);
void __ct__Q32UI4Text4InfoFv(TextInfo*);
void __ct__Q22UI18DriverModelControlFv(void*);
void __dt__Q22UI18DriverModelControlFv(void*, int);                      // DriverModelControl: destructor
void load__Q22UI18DriverModelControlFPCcl(void*, const char*, s32);         // DriverModelControl: load
void MiiNameMsgPrinter_construct(void*);                           // text printer: constructor
void MiiNameMsgPrinter_destroy(void*, int);
void MiiNameMsgPrinter_load(void*);
void MiiNameMsgPrinter_printMessage(void*, u32);
void requestEnd__Q32UI5Pages10ActionLessFv(void*);                           // closes the wait page
void setMessageBoxMsg__Q32UI5Pages5YesNoFUlPQ32UI4Text4Info(void*, s32, const TextInfo*);    // yes or no page: question
 // yes or no page: buttons
void setNextSection__Q22UI10SectionMgrFQ22UI9SectionIdUl(SectionMgr*, s32, u32);
void requestSceneChange__Q22UI10SectionMgrFlUl(SectionMgr*, s32, u32);
void createMoviePlayer__Q22UI7SectionFv(Section*);
void showMemoryError__Q22UI14RKSYSRequesterFv(void*);
void notifyNewLicenseContent__Q22UI14RKSYSRequesterFv(void*);
bool get__Q26System11UnlockFlagsCFi(const UnlockFlags*, s32);
void set__Q26System11UnlockFlagsFi(UnlockFlags*, s32);
s32 isPal50__Q26System13SystemManagerFv();
GameScene* getGameScene();
void createEFBCopyTex__6ScnMgrFv();                          // prepares the screen capture
} // extern "C"
namespace UI {
template <class R, class A> class PtmfHolderBase_1A;
class MoviePlayer {
public:
    void prepare(const char** thpPaths, unsigned long thpCount, PtmfHolderBase_1A<void, unsigned long>* onMoviePrepared, bool r7);
};
}
static inline void fn_1_ECCF4(void* mp, const char** paths, s32 count, Handler* h, s32 playsOnce) {
    ((UI::MoviePlayer*)mp)->prepare(paths, (unsigned long)count, (UI::PtmfHolderBase_1A<void, unsigned long>*)h, (bool)playsOnce);
}
extern "C" {
void** AJPGCreator_construct(void*, u32, void*);      // picture encoder: constructor
u32 AJPGCreator_createImage(void**, void*, u16, u16, s32, void*);
s32 ServerMgr_getServerState(void*);
s32 ServerMgr_getState(void*);
s32 fn_1_158C00(void*);
s32 ServerMgr_getError(void*);
bool ServerMgr_requestMsgBoardPublish(void*, u16*, s32, void*, void**); // posts on the message board
s32 fn_1_344BF0();                                 // the next section after a cup

const char* StaffRollControl_getTypeName();
StaffRollControl* fn_1_BAA34(StaffRollControl*); StaffRollControl* StaffRollControl_destroy(StaffRollControl*, int);
void StaffRollControl_load(StaffRollControl*, const char*, const char*); void StaffRollControl_initSelf(StaffRollControl*); void StaffRollControl_appearAnimated(StaffRollControl*); void StaffRollControl_disappearAnimated(StaffRollControl*);
StaffRollText* StaffRollText_construct(StaffRollText*); StaffRollText* StaffRollText_destroy(StaffRollText*, int);
void StaffRollPage_onClick(StaffRoll*);
const char* EndingMovieControl_getTypeName(); EndingMovieControl* EndingMovieControl_construct(EndingMovieControl*); EndingMovieControl* EndingMovieControl_destroy(EndingMovieControl*, int);
void EndingMovieControl_load(EndingMovieControl*, const char*); void EndingMovieControl_initSelf(EndingMovieControl*); void EndingMovieControl_fadeIn(EndingMovieControl*); void EndingMovieControl_fadeOut(EndingMovieControl*); bool EndingMovieControl_isCurrentAnimation1Or2(EndingMovieControl*);
void EndingMoviePage_onMovieActivate(EndingMovie*);
void CreditsCongratsPage_onClick(CreditsCongrats*); void CreditsCongratsPage_publish(CreditsCongrats*); void CreditsCongratsPage_afterPublish(CreditsCongrats*); void CreditsCongratsPage_afterPublishMsg(CreditsCongrats*); void CreditsCongratsPage_afterDontPostTooMany(CreditsCongrats*); void CreditsCongratsPage_handlePublishError(CreditsCongrats*); void fn_1_BD3D0(CreditsCongrats*);
void* StaffRollControl_GetRuntimeTypeInfo(); void* EndingMovieControl_GetRuntimeTypeInfo(); void* StaffRollPage_GetRuntimeTypeInfo(); void* EndingMoviePage_GetRuntimeTypeInfo(); void* CreditsCongratsPage_GetRuntimeTypeInfo();

extern void* lbl_1_data_57E4[]; // vtable of CreditsCongrats
extern void* lbl_1_data_5848[]; // vtable of its handler
extern void* lbl_1_data_5854[]; // vtable of EndingMovie
extern void* lbl_1_data_58B8[]; // vtable of its handler
extern void* lbl_1_data_58D0[]; // vtable of EndingMovieControl
extern void* lbl_1_data_590C[]; // vtable of StaffRoll
extern void* lbl_1_data_5970[]; // vtable of its handler
extern void* lbl_1_data_5988[]; // vtable of StaffRollControl
}

inline TextInfo::TextInfo() { __ct__Q32UI4Text4InfoFv(this); }

inline void Handler::set(void* handlerVtable, void* page, MemberFunction function) {
    vtable = handlerVtable;
    owner = page;
    method = function;
}

// The same cast exists written out once and split in two. The original used both.
inline Page* castPage(Page* page, const RuntimeTypeInfo* info) {
    if (page == 0) return 0;
    const RuntimeTypeInfo* type = info;
    if (page && page->getRuntimeTypeInfo()->IsDerivedFrom(type)) return page;
    return 0;
}

template <class T, const RuntimeTypeInfo* Type>
inline T* derivedCast(Page* page) {
    const RuntimeTypeInfo* type = Type;
    if (page && page->getRuntimeTypeInfo()->IsDerivedFrom(type)) return (T*)page;
    return 0;
}

template <class T, const RuntimeTypeInfo* Type>
inline T* dynamicCast(Page* page) {
    if (page == 0) return 0;
    return derivedCast<T, Type>(page);
}

#define SECTION (sInstance__Q22UI10SectionMgr->section)

inline Pane* getPane(EndingMovieControl* control, const char* name) { return getPaneByName__Q22UI10BaseLayoutCFPCc(control->layout, name); }

#define ALIGNED __attribute__((aligned(4)))

extern "C" {

/* StaffRollControl_getTypeName */
const char* StaffRollControl_getTypeName() { return "StaffRollControl"; }

/* fn_1_BAA34 */
StaffRollControl* fn_1_BAA34(StaffRollControl* self) {
    __ct__Q22UI15LayoutUIControlFv(self);
    self->vtable = lbl_1_data_5988;
    return self;
}

/* StaffRollControl_destroy */
StaffRollControl* StaffRollControl_destroy(StaffRollControl* self, int flags) {
    if (self != 0) {
        __dt__Q22UI15LayoutUIControlFv(self, 0);
        if (flags > 0) __dl__FPv(self);
    }
    return self;
}

/* StaffRollControl_load */
void StaffRollControl_load(StaffRollControl* self, const char* layout, const char* variant) {
    UI::ControlLoader loader((UI::LayoutUIControl*)self);
    static const char fadeGroup[8] ALIGNED = "Fade";
    static const char hide[] ALIGNED = "Hide";
    static const char fadeIn[] ALIGNED = "Fadein";
    static const char show[] ALIGNED = "Show";
    static const char fadeOut[] ALIGNED = "Fadeout";
    const char* animations[] = { fadeGroup, hide, fadeIn, show, fadeOut, 0, 0 };
    loader.load("ending", layout, variant, animations);
}

/* StaffRollControl_initSelf */
void StaffRollControl_initSelf(StaffRollControl* self) { playAnimationAtFrame__Q22UI14AnimationGroupFUlf(getAnimationGroupById__Q22UI10UIAnimatorFUl(self->animator, 0), 0, 0.0f); }

/* StaffRollControl_appearAnimated */
void StaffRollControl_appearAnimated(StaffRollControl* self) { playAnimationAtFrame__Q22UI14AnimationGroupFUlf(getAnimationGroupById__Q22UI10UIAnimatorFUl(self->animator, 0), 1, 0.0f); }

/* StaffRollControl_disappearAnimated */
void StaffRollControl_disappearAnimated(StaffRollControl* self) { playAnimationAtFrame__Q22UI14AnimationGroupFUlf(getAnimationGroupById__Q22UI10UIAnimatorFUl(self->animator, 0), 3, 0.0f); }

static MemberFunction lbl_1_data_5788 = { 0, -1, (void*)StaffRollPage_onClick }; // skips the staff roll

/* __ct__Q32UI5Pages9StaffRollFv */
StaffRoll* __ct__Q32UI5Pages9StaffRollFv(StaffRoll* self) {
    __ct__Q22UI4PageFv(self);
    *(void**)self = lbl_1_data_590C;
    self->onClick.set(lbl_1_data_5970, self, lbl_1_data_5788);
    __ct__Q22UI22PageManipulatorManagerFv(self->manipulatorManager);
    __construct_array(self->texts, (void*)StaffRollText_construct, (void*)StaffRollText_destroy, sizeof(StaffRollText), 3);
    return self;
}

/* StaffRollText_construct */
StaffRollText* StaffRollText_construct(StaffRollText* self) {
    __ct__Q22UI15LayoutUIControlFv(self);
    void** vtable = lbl_1_data_5988;
    StaffRollControl* name = &self->name;
    self->title.vtable = vtable;
    __ct__Q22UI15LayoutUIControlFv(name);
    name->vtable = vtable;
    return self;
}

/* StaffRollText_destroy */
StaffRollText* StaffRollText_destroy(StaffRollText* self, int flags) {
    if (self != 0) {
        if ((u8*)self + 0x174 != 0) __dt__Q22UI15LayoutUIControlFv((u8*)self + 0x174, 0);
        if (self != 0) __dt__Q22UI15LayoutUIControlFv(self, 0);
        if (flags > 0) __dl__FPv(self);
    }
    return self;
}

/* StaffRollPage_destroy */
StaffRoll* StaffRollPage_destroy(StaffRoll* self, int flags) {
    if (self != 0) {
        __destroy_arr(self->texts, (void*)StaffRollText_destroy, sizeof(StaffRollText), 3);
        __dt__Q22UI22PageManipulatorManagerFv(self->manipulatorManager, -1);
        __dt__Q22UI4PageFv(self, 0);
        if (flags > 0) __dl__FPv(self);
    }
    return self;
}

// message ids of the job titles and names, and when they are shown
static const StaffRollEntry normalEntries[11] = {
        { { { 8910, 8911 }, { 0, 0 }, { 0, 0 } }, 420, 720 },
        { { { 8912, 8913 }, { 0, 0 }, { 0, 0 } }, 780, 1080 },
        { { { 0, 0 }, { 8914, 8915 }, { 0, 0 } }, 1455, 1815 },
        { { { 0, 0 }, { 8916, 8917 }, { 0, 0 } }, 2175, 2535 },
        { { { 0, 0 }, { 8918, 8919 }, { 8920, 8921 } }, 2880, 3240 },
        { { { 0, 0 }, { 8920, 8922 }, { 0, 0 } }, 3435, 3855 },
        { { { 0, 0 }, { 8923, 8924 }, { 8925, 8926 } }, 3975, 4335 },
        { { { 0, 0 }, { 8925, 8927 }, { 0, 0 } }, 4575, 4935 },
        { { { 0, 0 }, { 8928, 8929 }, { 8930, 8931 } }, 5055, 5415 },
        { { { 0, 0 }, { 8930, 8932 }, { 0, 0 } }, 5535, 5835 },
        { { { 0, 0 }, { 8933, 8934 }, { 8935, 8936 } }, 5955, 6255 }
};

static const StaffRollEntry trueEntries[18] = {
        { { { 0, 0 }, { 8940, 8941 }, { 8940, 8942 } }, 60, 420 },
        { { { 0, 0 }, { 8943, 8944 }, { 0, 0 } }, 540, 840 },
        { { { 0, 0 }, { 8945, 8946 }, { 8947, 8948 } }, 960, 1260 },
        { { { 0, 0 }, { 8949, 8950 }, { 8951, 8952 } }, 1380, 1740 },
        { { { 0, 0 }, { 8953, 8954 }, { 8953, 8955 } }, 1860, 2220 },
        { { { 0, 0 }, { 8953, 8956 }, { 8953, 8957 } }, 2340, 2700 },
        { { { 0, 0 }, { 8958, 8959 }, { 8960, 8961 } }, 2820, 3120 },
        { { { 0, 0 }, { 8962, 8963 }, { 8964, 8965 } }, 3240, 3600 },
        { { { 0, 0 }, { 8966, 8967 }, { 8968, 8969 } }, 3720, 4140 },
        { { { 0, 0 }, { 8970, 8971 }, { 8970, 8972 } }, 4260, 4680 },
        { { { 0, 0 }, { 8970, 8973 }, { 8974, 8975 } }, 4800, 5220 },
        { { { 0, 0 }, { 8976, 8977 }, { 8978, 8979 } }, 5340, 5760 },
        { { { 0, 0 }, { 8980, 8981 }, { 8982, 8983 } }, 5880, 6180 },
        { { { 0, 0 }, { 8984, 8985 }, { 8986, 8987 } }, 6300, 6660 },
        { { { 0, 0 }, { 8988, 8989 }, { 8988, 8993 } }, 6780, 7140 },
        { { { 8990, 8991 }, { 0, 0 }, { 0, 0 } }, 7260, 7560 },
        { { { 0, 8992 }, { 0, 0 }, { 0, 0 } }, 7680, 9000 },
        { { { 0, 0 }, { 0, 0 }, { 0, 0 } }, 0, 0 }
};

/* StaffRollPage_onInit */
void StaffRollPage_onInit(StaffRoll* self) {
    ((ManipulatorManager*)self->manipulatorManager)->init(1, 0);
    setManipulatorManager__Q22UI4PageFPQ22UI18ManipulatorManager(self, self->manipulatorManager);
    updatePlayerBitfield2__Q22UI18ManipulatorManagerFUl(self->manipulatorManager, 0);

    // only a player who has seen the credits before can skip them
    switch (SECTION->id) {
        case 0x39:
        case 0x3b:
            if (get__Q26System11UnlockFlagsCFi(&spInstance__Q26System15SaveDataManager->getCurrentLicense()->unlockFlags, 57)) {
                PageInputManager_setHandler(self->manipulatorManager, 2, &self->onClick, 0);
            }
            break;
        case 0x3a:
        case 0x3c:
            if (get__Q26System11UnlockFlagsCFi(&spInstance__Q26System15SaveDataManager->getCurrentLicense()->unlockFlags, 56)) {
                PageInputManager_setHandler(self->manipulatorManager, 2, &self->onClick, 0);
            }
            break;
    }

    initControlGroup__Q22UI4PageFl(self, 6);
    const char* variant;
    // the casts keep the compiler from joining the checks of each pair
    switch ((s32)(u32)SECTION->id) {
        case 0x39:
        case 0x3a:
            variant = "EndingDemoStaffRoll";
            break;
        case 0x3b:
        case 0x3c:
            variant = "EndingMovieStaffRoll";
            break;
    }
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, 0, &self->texts[0].title, 0);
    StaffRollControl_load(&self->texts[0].title, "StaffRollCenterTitle", variant);
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, 1, &self->texts[0].name, 0);
    StaffRollControl_load(&self->texts[0].name, "StaffRollCenterName", variant);
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, 2, &self->texts[1].title, 0);
    StaffRollControl_load(&self->texts[1].title, "StaffRollTopTitle", variant);
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, 3, &self->texts[1].name, 0);
    StaffRollControl_load(&self->texts[1].name, "StaffRollTopName", variant);
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, 4, &self->texts[2].title, 0);
    StaffRollControl_load(&self->texts[2].title, "StaffRollBottomTitle", variant);
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, 5, &self->texts[2].name, 0);
    StaffRollControl_load(&self->texts[2].name, "StaffRollBottomName", variant);

    switch ((s32)(u32)SECTION->id) {
        case 0x39:
        case 0x3a:
            self->entries = normalEntries;
            self->entryCount = 11;
            self->duration = 6290;
            break;
        case 0x3b:
        case 0x3c:
            self->entries = trueEntries;
            self->entryCount = 18;
            self->duration = 8060;
            break;
    }
    self->entry = 0;
    self->isHidden = true;
    self->hasStartedLate = true;
}

/* StaffRollPage_onActivate */
void StaffRollPage_onActivate(StaffRoll* self) {
    self->entry = 0;
    self->isHidden = true;
    self->isSkipped = false;
    self->hasStartedLate = true;
    s32 id = SECTION->id;
    if (id < 0x39) return;
    if (id > 0x3a) return;
    self->hasStartedLate = self->frame != 0;
}

/* StaffRollPage_beforeEntranceAnimations */
void StaffRollPage_beforeEntranceAnimations(StaffRoll* self) { endState__Q22UI4PageFv(self); }

/* StaffRollPage_beforeExitAnimations */
void StaffRollPage_beforeExitAnimations(StaffRoll* self) { endExitState__Q22UI4PageFv(self); }

/* StaffRollPage_afterControlUpdate */
void StaffRollPage_afterControlUpdate(StaffRoll* self) {
    if (self->pageState == 4 && sInstance__Q22UI10SectionMgr->sceneChange == 0) {
        if (self->isSkipped) {
            switch (SECTION->id) {
                case 0x39:
                case 0x3b:
                    setNextSection__Q22UI10SectionMgrFQ22UI9SectionIdUl(sInstance__Q22UI10SectionMgr, 0x3d, 0);
                    break;
                case 0x3a:
                case 0x3c:
                    setNextSection__Q22UI10SectionMgrFQ22UI9SectionIdUl(sInstance__Q22UI10SectionMgr, 0x3e, 0);
                    break;
            }
            requestSceneChange__Q22UI10SectionMgrFlUl(sInstance__Q22UI10SectionMgr, 0, 0xff);
        } else if (self->frame - self->hasStartedLate >= self->duration) {
            switch (SECTION->id) {
                case 0x39:
                    setNextSection__Q22UI10SectionMgrFQ22UI9SectionIdUl(sInstance__Q22UI10SectionMgr, 0x3b, 0);
                    break;
                case 0x3a:
                    setNextSection__Q22UI10SectionMgrFQ22UI9SectionIdUl(sInstance__Q22UI10SectionMgr, 0x3c, 0);
                    break;
                case 0x3b:
                    setNextSection__Q22UI10SectionMgrFQ22UI9SectionIdUl(sInstance__Q22UI10SectionMgr, 0x3d, 0);
                    break;
                case 0x3c:
                    setNextSection__Q22UI10SectionMgrFQ22UI9SectionIdUl(sInstance__Q22UI10SectionMgr, 0x3e, 0);
                    break;
            }
            requestSceneChange__Q22UI10SectionMgrFlUl(sInstance__Q22UI10SectionMgr, 0, 0xff);
        }
    }

    f32 frame = self->frame - self->hasStartedLate;
    if (self->entry < self->entryCount) {
        if (self->isHidden) {
            if (frame >= self->entries[self->entry].firstFrame) {
                for (s32 i = 0; i < 3; i++) {
                    TextInfo info;
                    info.messageIds[0] = self->entries[self->entry].texts[i].title;
                    info.messageIds[1] = self->entries[self->entry].texts[i].name;
                    if (self->entries[self->entry].texts[i].name != 0) {
                        if (self->entries[self->entry].texts[i].title != 0) {
                            setMessage__Q22UI15LayoutUIControlFUlPCQ32UI4Text4Info(&self->texts[i].title, 0x22c4, &info);
                            setMessage__Q22UI15LayoutUIControlFUlPCQ32UI4Text4Info(&self->texts[i].name, 0x22c5, &info);
                        } else {
                            resetMsg__Q22UI15LayoutUIControlFv(&self->texts[i].title);
                            setMessage__Q22UI15LayoutUIControlFUlPCQ32UI4Text4Info(&self->texts[i].name, 0x22c6, &info);
                        }
                    } else {
                        resetMsg__Q22UI15LayoutUIControlFv(&self->texts[i].title);
                        resetMsg__Q22UI15LayoutUIControlFv(&self->texts[i].name);
                    }
                    StaffRollControl_appearAnimated(&self->texts[i].title);
                    StaffRollControl_appearAnimated(&self->texts[i].name);
                }
                self->isHidden = false;
            }
        } else if (frame >= self->entries[self->entry].lastFrame) {
            for (s32 i = 0; i < 3; i++) {
                StaffRollControl_disappearAnimated(&self->texts[i].title);
                StaffRollControl_disappearAnimated(&self->texts[i].name);
            }
            self->isHidden = true;
            self->entry++;
        }
    }
}

/* StaffRollPage_setHasNotStarted */
void StaffRollPage_setHasNotStarted(StaffRoll* self) { self->hasStartedLate = self->frame != 0; }

/* StaffRollPage_onClick */
void StaffRollPage_onClick(StaffRoll* self) { self->isSkipped = true; }

/* EndingMovieControl_getTypeName */
const char* EndingMovieControl_getTypeName() { return "EndingMovieControl"; }

/* EndingMovieControl_construct */
EndingMovieControl* EndingMovieControl_construct(EndingMovieControl* self) {
    __ct__Q22UI15LayoutUIControlFv(self);
    self->vtable = lbl_1_data_58D0;
    return self;
}

/* EndingMovieControl_destroy */
EndingMovieControl* EndingMovieControl_destroy(EndingMovieControl* self, int flags) {
    if (self != 0) {
        __dt__Q22UI15LayoutUIControlFv(self, 0);
        if (flags > 0) __dl__FPv(self);
    }
    return self;
}

/* EndingMovieControl_load */
void EndingMovieControl_load(EndingMovieControl* self, const char* variant) {
    UI::ControlLoader loader((UI::LayoutUIControl*)self);
    static const char fadeGroup[] ALIGNED = "Fade";
    static const char hide[] ALIGNED = "Hide";
    static const char fadeIn[] ALIGNED = "Fadein";
    static const char show[] ALIGNED = "Show";
    static const char fadeOut[] ALIGNED = "Fadeout";
    const char* animations[] = { fadeGroup, hide, fadeIn, show, fadeOut, 0, 0 };
    loader.load("ending", "EndingMovie", variant, animations);

    Pane* pane = getPane(self, "movie_set");
    if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mModeFlags & System::RaceConfig::Settings::MODE_FLAG_MIRROR) pane->setScale(Scale2f(-1.0f, 1.0f));
}

/* EndingMovieControl_initSelf */
void EndingMovieControl_initSelf(EndingMovieControl* self) { playAnimationAtFrame__Q22UI14AnimationGroupFUlf(getAnimationGroupById__Q22UI10UIAnimatorFUl(self->animator, 0), 0, 0.0f); }

/* EndingMovieControl_fadeIn */
void EndingMovieControl_fadeIn(EndingMovieControl* self) { playAnimationAtFrame__Q22UI14AnimationGroupFUlf(getAnimationGroupById__Q22UI10UIAnimatorFUl(self->animator, 0), 1, 0.0f); }

/* EndingMovieControl_fadeOut */
void EndingMovieControl_fadeOut(EndingMovieControl* self) { playAnimationAtFrame__Q22UI14AnimationGroupFUlf(getAnimationGroupById__Q22UI10UIAnimatorFUl(self->animator, 0), 3, 0.0f); }

/* EndingMovieControl_isCurrentAnimation1Or2 */
bool EndingMovieControl_isCurrentAnimation1Or2(EndingMovieControl* self) {
    s32 animation = getAnimationGroupById__Q22UI10UIAnimatorCFUl(self->animator, 0)->currentAnimation;
    return (u32)(animation - 1) <= 1;
}

static const char normalPath[] ALIGNED = "thp/ending/ending_normal.thp";
static const char truePath[] ALIGNED = "thp/ending/ending_true.thp";
static const char normalPath50[] ALIGNED = "thp/ending/ending_normal_50.thp";
static const char truePath50[32] ALIGNED = "thp/ending/ending_true_50.thp";
static const char* normalMovie[] = { normalPath };
static const char* trueMovie[] = { truePath };
static const char* normalMovie50[] = { normalPath50 };
static const char* trueMovie50[] = { truePath50 };

static MemberFunction lbl_1_data_57A4 = { 0, -1, (void*)EndingMoviePage_onMovieActivate }; // the movie is prepared

/* __ct__Q32UI5Pages11EndingMovieFv */
EndingMovie* __ct__Q32UI5Pages11EndingMovieFv(EndingMovie* self) {
    __ct__Q22UI4PageFv(self);
    *(void**)self = lbl_1_data_5854;
    self->onMoviePrepared.set(lbl_1_data_58B8, self, lbl_1_data_57A4);
    __ct__Q22UI18ManipulatorManagerFv(self->manipulatorManager);
    __construct_array(self->controls, (void*)EndingMovieControl_construct, (void*)EndingMovieControl_destroy, sizeof(EndingMovieControl), 2);
    return self;
}

/* EndingMoviePage_destroy */
EndingMovie* EndingMoviePage_destroy(EndingMovie* self, int flags) {
    if (self != 0) {
        __destroy_arr(self->controls, (void*)EndingMovieControl_destroy, sizeof(EndingMovieControl), 2);
        __dt__Q22UI18ManipulatorManagerFv(self->manipulatorManager, -1);
        __dt__Q22UI4PageFv(self, 0);
        if (flags > 0) __dl__FPv(self);
    }
    return self;
}

/* EndingMoviePage_onInit */
void EndingMoviePage_onInit(EndingMovie* self) {
    ((ManipulatorManager*)self->manipulatorManager)->init(0, 0);
    setManipulatorManager__Q22UI4PageFPQ22UI18ManipulatorManager(self, self->manipulatorManager);
    initControlGroup__Q22UI4PageFl(self, 2);
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, 0, &self->controls[0], 0);
    EndingMovieControl_load(&self->controls[0], "MovieTopLeft");
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, 1, &self->controls[1], 0);
    EndingMovieControl_load(&self->controls[1], "MovieBottomRight");
    createMoviePlayer__Q22UI7SectionFv(SECTION);
}

/* EndingMoviePage_onActivate */
void EndingMoviePage_onActivate(EndingMovie* self) {
    self->firstFrame = -1;
    switch (SECTION->id) {
        case 0x3b:
            if (isPal50__Q26System13SystemManagerFv()) {
                fn_1_ECCF4(SECTION->moviePlayer, normalMovie50, 1, &self->onMoviePrepared, 1);
            } else {
                fn_1_ECCF4(SECTION->moviePlayer, normalMovie, 1, &self->onMoviePrepared, 1);
            }
            break;
        case 0x3c:
            if (isPal50__Q26System13SystemManagerFv()) {
                fn_1_ECCF4(SECTION->moviePlayer, trueMovie50, 1, &self->onMoviePrepared, 1);
            } else {
                fn_1_ECCF4(SECTION->moviePlayer, trueMovie, 1, &self->onMoviePrepared, 1);
            }
            break;
    }
}

/* EndingMoviePage_afterEntranceAnimations */
void EndingMoviePage_afterEntranceAnimations(EndingMovie* self) {}

/* EndingMoviePage_afterControlUpdate */
void EndingMoviePage_afterControlUpdate(EndingMovie* self) {
    if (self->firstFrame < 0) return;
    s32 frame = self->frame;
    frame -= self->firstFrame;
    s32 shown = -1;
    if (frame >= 60 && frame <= 1859) {
        shown = 0;
    } else if (frame >= 1860 && frame <= 3659) {
        shown = 1;
    } else if (frame >= 3660 && frame <= 5339) {
        shown = 0;
    } else if (frame >= 5340 && frame <= 7259) {
        shown = 1;
    }
    for (s32 i = 0; i < 2; i++) {
        if (i == shown) {
            if (!EndingMovieControl_isCurrentAnimation1Or2(&self->controls[i])) EndingMovieControl_fadeIn(&self->controls[i]);
        } else {
            if (EndingMovieControl_isCurrentAnimation1Or2(&self->controls[i])) EndingMovieControl_fadeOut(&self->controls[i]);
        }
    }
}

/* EndingMoviePage_onMovieActivate */
void EndingMoviePage_onMovieActivate(EndingMovie* self) {
    self->firstFrame = self->frame;
    if (self->firstFrame < 0) self->firstFrame = 0;
    StaffRoll* page = dynamicCast<StaffRoll, &lbl_1_bss_44EC>(SECTION->staffRoll);
    StaffRollPage_setHasNotStarted(page);
}

static MemberFunction lbl_1_data_57B0 = { 0, -1, (void*)CreditsCongratsPage_onClick }; // closes the picture

/* __ct__Q32UI5Pages15CreditsCongratsFv */
CreditsCongrats* __ct__Q32UI5Pages15CreditsCongratsFv(CreditsCongrats* self) {
    __ct__Q22UI4PageFv(self);
    *(void**)self = lbl_1_data_57E4;
    self->onClick.set(lbl_1_data_5848, self, lbl_1_data_57B0);
    __ct__Q22UI22PageManipulatorManagerFv(self->manipulatorManager);
    __ct__Q22UI15LayoutUIControlFv(self->background);
    __ct__Q22UI18DriverModelControlFv(self->model);
    MiiNameMsgPrinter_construct(self->printer);
    return self;
}

/* CreditsCongratsPage_destroy */
CreditsCongrats* CreditsCongratsPage_destroy(CreditsCongrats* self, int flags) {
    if (self != 0) {
        *(void**)self = lbl_1_data_57E4;
        __dla__FPv(self->encoderBuffer);
        __dla__FPv(self->mailBuffer);
        __dl__FPv(self->encoder);
        MiiNameMsgPrinter_destroy(self->printer, -1);
        __dt__Q22UI18DriverModelControlFv(self->model, -1);
        __dt__Q22UI15LayoutUIControlFv(self->background, -1);
        __dt__Q22UI22PageManipulatorManagerFv(self->manipulatorManager, -1);
        __dt__Q22UI4PageFv(self, 0);
        if (flags > 0) __dl__FPv(self);
    }
    return self;
}

/* CreditsCongratsPage_onInit */
void CreditsCongratsPage_onInit(CreditsCongrats* self) {
    ((ManipulatorManager*)self->manipulatorManager)->init(1, 0);
    setManipulatorManager__Q22UI4PageFPQ22UI18ManipulatorManager(self, self->manipulatorManager);
    PageInputManager_setHandler(self->manipulatorManager, 0, &self->onClick, 0);
    initControlGroup__Q22UI4PageFl(self, 2);
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, 0, self->background, 0);
    {
        UI::ControlLoader loader((UI::LayoutUIControl*)self->background);
        switch (SECTION->id) {
            case 0x3d: loader.load("ending", "EndingCloseBG", "NormalEndingBG", 0); break;
            case 0x3e: loader.load("ending", "EndingCloseBG", "TrueEndingBG", 0); break;
        }
    }
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, 1, self->model, 0);
    if (SECTION->id == 0x3d) {
        load__Q22UI18DriverModelControlFPCcl(self->model, "MiiModelNormal", 0);
    } else if (SECTION->id == 0x3e) {
        load__Q22UI18DriverModelControlFPCcl(self->model, "MiiModelTrue", 0);
    }
    self->encoderBuffer = __nwa__FUlPQ23EGG4Heapi(0xab000, getGameScene()->heap, 0x20);
    self->mailBuffer = __nwa__FUlPQ23EGG4Heapi(0x2c4b8, getGameScene()->heap, 0x20);
    void** encoder = (void**)__nw__FUl(8);
    if (encoder != 0) encoder = AJPGCreator_construct(encoder, 0x14000, getGameScene()->heap);
    self->encoder = encoder;
    MiiNameMsgPrinter_load(self->printer);
    createEFBCopyTex__6ScnMgrFv();
}

/* CreditsCongratsPage_onActivate */
void CreditsCongratsPage_onActivate(CreditsCongrats* self) {
    self->isClicked = false;
    switch (SECTION->id) {
        case 0x3d:
            if (!get__Q26System11UnlockFlagsCFi(&spInstance__Q26System15SaveDataManager->getCurrentLicense()->unlockFlags, 57)) {
                set__Q26System11UnlockFlagsFi(&spInstance__Q26System15SaveDataManager->getCurrentLicense()->unlockFlags, 57);
                notifyNewLicenseContent__Q22UI14RKSYSRequesterFv(sInstance__Q22UI10SectionMgr->saveGhostManager);
            }
            break;
        case 0x3e:
            if (!get__Q26System11UnlockFlagsCFi(&spInstance__Q26System15SaveDataManager->getCurrentLicense()->unlockFlags, 56)) {
                set__Q26System11UnlockFlagsFi(&spInstance__Q26System15SaveDataManager->getCurrentLicense()->unlockFlags, 56);
                notifyNewLicenseContent__Q22UI14RKSYSRequesterFv(sInstance__Q22UI10SectionMgr->saveGhostManager);
            }
            break;
    }
}

/* CreditsCongratsPage_afterControlUpdate */
void CreditsCongratsPage_afterControlUpdate(CreditsCongrats* self) {
    if (self->state == 0 && self->frame == 0) sStateFlags__Q26System9GameScene |= 0x10;
    if (self->pageState != 4) return;
    switch (self->state) {
        case 0: {
            if (spInstance__Q26System8RKSystem->display->fader->isFading()) break;
            u32 size = AJPGCreator_createImage(self->encoder, lbl_1_bss_4198->texture->pixels, 512, 456, 100, self->encoderBuffer);
            self->picture = *self->encoder;
            self->pictureSize = size;
            switch (SECTION->id) {
                case 0x3d: MiiNameMsgPrinter_printMessage(self->printer, 0x20d5); break;
                case 0x3e: MiiNameMsgPrinter_printMessage(self->printer, 0x20d6); break;
            }
            self->state = 1;
            break;
        }
        case 1:
            if (self->isClicked) {
                if (sInstance__Q22UI10SectionMgr->saveGhostManager->isSavingDisabled) {
                    fn_1_BD3D0(self);
                } else {
                    Page* page = dynamicCast<Page, &typeInfo__Q32UI5Pages9YesNoFull>(SECTION->yesNoPage);
                    playSound__Q22UI4PageFUlUl(self, 0x39, -1);
                    setTransitionSound__Q22UI4PageFUlUl(page, 0, 0);
                    page->reset();
                    setMessageBoxMsg__Q32UI5Pages5YesNoFUlPQ32UI4Text4Info(page, 0x1e17, 0);
                    fn_1_142250(page, 0, 0x7d2, 0, -1, 0);
                    fn_1_142250(page, 1, 0x7d3, 0, -1, 0);
                    self->addPageLayer(0x53, 0);
                    self->state = 2;
                }
            }
            break;
        case 3:
            if (ServerMgr_getServerState(ptr_Nwc24Manager__6System) != 1) {
                Page* page = castPage(SECTION->waitPage, &typeInfo__Q32UI5Pages10AutoEnding);
                requestEnd__Q32UI5Pages10ActionLessFv(page);
            }
            break;
    }
}

/* CreditsCongratsPage_onResumt */
void CreditsCongratsPage_onResumt(CreditsCongrats* self) {
    switch (self->state) {
        case 2: {
            YesNoPage* page = (YesNoPage*)castPage(SECTION->yesNoPage, &typeInfo__Q32UI5Pages9YesNoFull);
            if (page->choice == 0) {
                CreditsCongratsPage_publish(self);
            } else {
                fn_1_BD3D0(self);
            }
            break;
        }
        case 3:
            if (ServerMgr_getState(ptr_Nwc24Manager__6System) == 1) {
                CreditsCongratsPage_afterPublish(self);
            } else {
                CreditsCongratsPage_handlePublishError(self);
            }
            break;
        case 4: CreditsCongratsPage_afterPublishMsg(self); break;
        case 5: CreditsCongratsPage_afterDontPostTooMany(self); break;
        case 6:
        case 7: fn_1_BD3D0(self); break;
    }
}

/* CreditsCongratsPage_onClick */
void CreditsCongratsPage_onClick(CreditsCongrats* self) { self->isClicked = true; }

/* CreditsCongratsPage_publish */
void CreditsCongratsPage_publish(CreditsCongrats* self) {
    if (ServerMgr_requestMsgBoardPublish(ptr_Nwc24Manager__6System, self->message, 3, self->mailBuffer, &self->picture)) {
        Page* page = dynamicCast<Page, &typeInfo__Q32UI5Pages10AutoEnding>(SECTION->waitPage);
        page->reset();
        page->setMessage(0x1e18, 0);
        self->addPageLayer(0x4f, 0);
        self->state = 3;
    } else {
        CreditsCongratsPage_handlePublishError(self);
    }
}

/* CreditsCongratsPage_afterPublish */
void CreditsCongratsPage_afterPublish(CreditsCongrats* self) {
    Page* page = dynamicCast<Page, &typeInfo__Q32UI5Pages10MessageBox>(SECTION->messagePage);
    page->reset();
    page->setMessage(0x1e19, 0);
    self->addPageLayer(0x51, 0);
    self->state = 4;
}

/* CreditsCongratsPage_afterPublishMsg */
void CreditsCongratsPage_afterPublishMsg(CreditsCongrats* self) {
    Page* page = dynamicCast<Page, &typeInfo__Q32UI5Pages10MessageBox>(SECTION->messagePage);
    page->reset();
    page->setMessage(0x1e1a, 0);
    self->addPageLayer(0x51, 0);
    self->state = 5;
}

/* CreditsCongratsPage_afterDontPostTooMany */
void CreditsCongratsPage_afterDontPostTooMany(CreditsCongrats* self) {
    Page* page = dynamicCast<Page, &typeInfo__Q32UI5Pages10MessageBox>(SECTION->messagePage);
    page->reset();
    page->setMessage(0x1e1b, 0);
    self->addPageLayer(0x51, 0);
    self->state = 6;
}

/* CreditsCongratsPage_handlePublishError */
void CreditsCongratsPage_handlePublishError(CreditsCongrats* self) {
    Page* page = dynamicCast<Page, &typeInfo__Q32UI5Pages10MessageBox>(SECTION->messagePage);
    page->reset();
    u32 messageId = 0;
    switch (ServerMgr_getError(ptr_Nwc24Manager__6System)) {
        case 1: messageId = 0x18a6; break;
        case 2: messageId = 0x18a7; break;
        case 3: messageId = 0x18a8; break;
        case 4: messageId = 0x18a9; break;
        case 5: messageId = 0x18aa; break;
        case 6: messageId = 0x18ab; break;
        case 8: messageId = 0x18ad; break;
        case 9: messageId = 0x815; break;
        case 7:
            showMemoryError__Q22UI14RKSYSRequesterFv(sInstance__Q22UI10SectionMgr->saveGhostManager);
            return;
    }
    TextInfo info;
    info.numbers[0] = fn_1_158C00(ptr_Nwc24Manager__6System);
    page->setMessage(messageId, &info);
    self->addPageLayer(0x51, 0);
    self->state = 7;
}

/* fn_1_BD3D0 */
void fn_1_BD3D0(CreditsCongrats* self) {
    switch (SECTION->id) {
        case 0x3d: {
            s32 next = fn_1_344BF0();
            if (next == -1) {
                setNextSection__Q22UI10SectionMgrFQ22UI9SectionIdUl(sInstance__Q22UI10SectionMgr, 0x41, 0);
                requestSceneChange__Q22UI10SectionMgrFlUl(sInstance__Q22UI10SectionMgr, 0, 0xff);
            } else {
                setNextSection__Q22UI10SectionMgrFQ22UI9SectionIdUl(sInstance__Q22UI10SectionMgr, next, 0);
                requestSceneChange__Q22UI10SectionMgrFlUl(sInstance__Q22UI10SectionMgr, 0, 0xff);
            }
            break;
        }
        case 0x3e:
            setNextSection__Q22UI10SectionMgrFQ22UI9SectionIdUl(sInstance__Q22UI10SectionMgr, 0x3f, 0);
            requestSceneChange__Q22UI10SectionMgrFlUl(sInstance__Q22UI10SectionMgr, 0, 0xff);
            break;
    }
    self->state = 8;
}

/* CreditsCongratsPage_GetRuntimeTypeInfo */
void* CreditsCongratsPage_GetRuntimeTypeInfo() { return &lbl_1_bss_44F8; }
/* EndingMoviePage_GetRuntimeTypeInfo */
void* EndingMoviePage_GetRuntimeTypeInfo() { return &lbl_1_bss_44F4; }
/* EndingMovieControl_GetRuntimeTypeInfo */
void* EndingMovieControl_GetRuntimeTypeInfo() { return &lbl_1_bss_44F0; }
/* StaffRollPage_GetRuntimeTypeInfo */
void* StaffRollPage_GetRuntimeTypeInfo() { return &lbl_1_bss_44EC; }
/* StaffRollControl_GetRuntimeTypeInfo */
void* StaffRollControl_GetRuntimeTypeInfo() { return &lbl_1_bss_44E8; }

struct Owner;
struct HandlerCall {
    void* vtable;
    Owner* owner;
    void (Owner::*method)(u32);
};

/* TriggerPtmf_805CD88C */
void TriggerPtmf_805CD88C(HandlerCall* self, u32 player) { (self->owner->*self->method)(player); }
/* TriggerPtmf_805CD8BC */
void TriggerPtmf_805CD8BC(HandlerCall* self, u32 movie) { (self->owner->*self->method)(movie); }
/* TriggerPtmf_805CD8EC */
void TriggerPtmf_805CD8EC(HandlerCall* self, u32 player) { (self->owner->*self->method)(player); }

// functions of the base classes that the tables point to
void getTypeName__Q22UI4PageCFv();
void getNextPage__Q22UI4PageCFv();
void isHomeMenuWorking__Q22UI4PageCFv();
void isDVDEnabled__Q22UI4PageFv();
void changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf();
void changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf();
void addPageLayer__Q22UI4PageFQ22UI6PageIdUl();
void onDispose__Q22UI4PageFv();
void onDeactivate__Q22UI4PageFv();
void beforeEntranceAnimations__Q22UI4PageFv();
void afterEntranceAnimations__Q22UI4PageFv();
void beforeExitAnimations__Q22UI4PageFv();
void afterExitAnimations__Q22UI4PageFv();
void beforeControlUpdate__Q22UI4PageFv();
void onUpdate__Q22UI4PageFv();
void onSectionChange__Q22UI4PageFv();
void vf5C__Q22UI4PageFv();
void onResume__Q22UI4PageFv();
void init__Q22UI15LayoutUIControlFv();
void update__Q22UI15LayoutUIControlFv();
void draw__Q22UI15LayoutUIControlFi();
void onUpdate__Q22UI9UIControlFv();
void setPositionAnim__Q22UI9UIControlFRQ22UI7Elementf();
void onPlayAnimSound__Q22UI9UIControlFUlUl();
void vf30__Q22UI15LayoutUIControlFv();
void vf34__Q22UI9UIControlFv();
void loadLayout__Q22UI15LayoutUIControlFPCcPCc();

void* lbl_1_data_57E4[] = {
    0, 0, (void*)CreditsCongratsPage_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q22UI4PageCFv, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl, (void*)CreditsCongratsPage_onInit, (void*)onDispose__Q22UI4PageFv,
    (void*)CreditsCongratsPage_onActivate, (void*)onDeactivate__Q22UI4PageFv, (void*)beforeEntranceAnimations__Q22UI4PageFv, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q22UI4PageFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)CreditsCongratsPage_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv, (void*)CreditsCongratsPage_onResumt, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)CreditsCongratsPage_GetRuntimeTypeInfo
};
void* lbl_1_data_5848[] = {
    0, 0, (void*)TriggerPtmf_805CD88C
};
void* lbl_1_data_5854[] = {
    0, 0, (void*)EndingMoviePage_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q22UI4PageCFv, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl, (void*)EndingMoviePage_onInit, (void*)onDispose__Q22UI4PageFv,
    (void*)EndingMoviePage_onActivate, (void*)onDeactivate__Q22UI4PageFv, (void*)beforeEntranceAnimations__Q22UI4PageFv, (void*)EndingMoviePage_afterEntranceAnimations,
    (void*)beforeExitAnimations__Q22UI4PageFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)EndingMoviePage_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q22UI4PageFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)EndingMoviePage_GetRuntimeTypeInfo
};
void* lbl_1_data_58B8[] = {
    0, 0, (void*)TriggerPtmf_805CD8BC, 0,
    0, 0
};
void* lbl_1_data_58D0[] = {
    0, 0, (void*)EndingMovieControl_destroy, (void*)init__Q22UI15LayoutUIControlFv,
    (void*)update__Q22UI15LayoutUIControlFv, (void*)draw__Q22UI15LayoutUIControlFi, (void*)EndingMovieControl_initSelf, (void*)onUpdate__Q22UI9UIControlFv,
    (void*)setPositionAnim__Q22UI9UIControlFRQ22UI7Elementf, (void*)onPlayAnimSound__Q22UI9UIControlFUlUl, (void*)EndingMovieControl_GetRuntimeTypeInfo, (void*)EndingMovieControl_getTypeName,
    (void*)vf30__Q22UI15LayoutUIControlFv, (void*)vf34__Q22UI9UIControlFv, (void*)loadLayout__Q22UI15LayoutUIControlFPCcPCc
};
void* lbl_1_data_590C[] = {
    0, 0, (void*)StaffRollPage_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q22UI4PageCFv, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl, (void*)StaffRollPage_onInit, (void*)onDispose__Q22UI4PageFv,
    (void*)StaffRollPage_onActivate, (void*)onDeactivate__Q22UI4PageFv, (void*)StaffRollPage_beforeEntranceAnimations, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)StaffRollPage_beforeExitAnimations, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)StaffRollPage_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q22UI4PageFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)StaffRollPage_GetRuntimeTypeInfo
};
void* lbl_1_data_5970[] = {
    0, 0, (void*)TriggerPtmf_805CD8EC, 0,
    0, 0
};
void* lbl_1_data_5988[] = {
    0, 0, (void*)StaffRollControl_destroy, (void*)init__Q22UI15LayoutUIControlFv,
    (void*)update__Q22UI15LayoutUIControlFv, (void*)draw__Q22UI15LayoutUIControlFi, (void*)StaffRollControl_initSelf, (void*)onUpdate__Q22UI9UIControlFv,
    (void*)setPositionAnim__Q22UI9UIControlFRQ22UI7Elementf, (void*)onPlayAnimSound__Q22UI9UIControlFUlUl, (void*)StaffRollControl_GetRuntimeTypeInfo, (void*)StaffRollControl_getTypeName,
    (void*)vf30__Q22UI15LayoutUIControlFv, (void*)vf34__Q22UI9UIControlFv, (void*)loadLayout__Q22UI15LayoutUIControlFPCcPCc
};
}
