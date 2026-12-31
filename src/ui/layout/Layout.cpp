// Layouts of the menus: the layout of a control (MainLayout) with its text and movie panes, the layouts that are only
// used as pictures (PictureLayout), and the lists that keep each layout folder loaded once.
// Class layouts adapted from Pulsar (MIT, Copyright (c) 2023 MelgMKW). The list of child panes is based on ogws
// (kiwi515).

#pragma legacy_struct_alignment off

#include <stdio.h>
#include <string.h>

#include <egg/core/eggHeap.hpp>
#include <system/GameScene.hpp>
#include <system/ResourceManager.hpp>
#include <ui/Movie.hpp>
#include <ui/UITypes.hpp>
#include <ui/text/Text.hpp>


extern "C" {
extern const char* lbl_1_data_5BD8[6]; // names of the font files
extern UI::Text::FontMgr* lbl_1_bss_4518;
void FontRefLink_construct(void* link);
void __construct_array(void* array, void (*constructor)(void*), void (*destructor)(void*, int), size_t size, size_t count);
void __destroy_arr(void* array, void (*destructor)(void*, int), size_t size, size_t count);
void __dt__Q22UI10LayoutFontFv(void* link, int type);
}

namespace nw4r {
namespace lyt {

// A pane with a frame.
class Window : public Pane {
public:
    virtual ~Window();
    NW4R_UT_RTTI_DECL(Window);
};

} // namespace lyt
} // namespace nw4r

namespace UI {

using nw4r::lyt::DrawInfo;
using nw4r::lyt::Group;
using nw4r::lyt::Pane;
using nw4r::lyt::Picture;
using nw4r::lyt::TextBox;
using nw4r::lyt::Window;
using ::System::ResourceManager;

// The name of PaneManager::checkForUserInfo in the symbol list ends with char, but the original takes an int.
extern "C" bool checkForUserInfo__Q22UI11PaneManagerFPQ34nw4r3lyt4Panec(Pane* pane, s32 info);

#define CHECK_POINTER(p, line) \
    ((p) != nullptr ? (void)0 : Panic("LinkList.h", line, "NW4R:Pointer must not be NULL (" #p ")"))

// The list of the panes below a pane, which is a nw4r::ut::LinkList. The original was built with a version of that class
// that checks each pointer.
class ChildList {
public:
    typedef nw4r::ut::LinkListNode Node;
    typedef nw4r::ut::detail::LinkListImpl::Iterator NodeIterator;

    static Pane* getPointerFromNode(Node* p) {
        CHECK_POINTER(p, 0x23d);
        return reinterpret_cast<Pane*>(reinterpret_cast<u8*>(p) - offsetof(nw4r::lyt::detail::PaneBase, mLink));
    }

    class Iterator {
    public:
        explicit Iterator(NodeIterator it) : mIterator(it) {}
        Iterator& operator++() {
            ++mIterator;
            return *this;
        }
        Pane* operator->() const { return getPointerFromNode(mIterator.operator->()); }
        Pane& operator*() const {
            Pane* p = operator->();
            CHECK_POINTER(p, 0x193);
            return *p;
        }
        friend bool operator==(Iterator lhs, Iterator rhs) { return lhs.mIterator == rhs.mIterator; }
        friend bool operator!=(Iterator lhs, Iterator rhs) { return !(lhs == rhs); }

    private:
        NodeIterator mIterator;
    };

    Iterator getBeginIter() { return Iterator(NodeIterator(mNode.GetNext())); }
    Iterator getEndIter() { return Iterator(NodeIterator(&mNode)); }

private:
    u32 mSize;
    Node mNode;
};

static inline ChildList& getChildList(Pane* pane) { return reinterpret_cast<ChildList&>(pane->GetChildList()); }

// One folder of an archive with layout files.
class LayoutResourceLink {
public:
    LayoutResourceLink();
    ~LayoutResourceLink();

    nw4r::ut::LinkListNode mLink;
    u8 mArchive[0x1c];
    char mRootDirectory[0x80];
};
static_assert(sizeof(LayoutResourceLink) == 0xa4);

static inline EGG::Heap* getLayoutHeap() { return ::getGameScene()->getStructHeap(0); }

class LayoutResources {
public:
    LayoutResources() : mLinks(nullptr), mArchiveCount(0) {}
    virtual ~LayoutResources();

    void allocate(EGG::Heap* heap, u16 archiveCount) {
        mLinks = new (heap, 4) LayoutResourceLink[archiveCount];
        mArchiveCount = 0;
        if (mLinks != nullptr) {
            mArchiveCount = archiveCount;
        }
    }

    LayoutResourceLink* mLinks; // one for each archive
    u16 mArchiveCount;
};
static_assert(sizeof(LayoutResources) == 0xc);

static inline const char* getFontName(u32 index) { return lbl_1_data_5BD8[index]; }
static inline nw4r::ut::Font* getFont(u32 index) { return lbl_1_bss_4518->mFonts[index]; }

// Finds the files of a layout folder in all archives of the menus.
class LayoutResourceAccessor {
public:
    enum { FONT_COUNT = 6 };

    // The array of fonts is built by hand, because the class of its links has no destructor in the library header.
    LayoutResourceAccessor() {
        __construct_array(mFonts, FontRefLink_construct, __dt__Q22UI10LayoutFontFv, sizeof(mFonts[0]), FONT_COUNT);
        mPrev = nullptr;
    }
    ~LayoutResourceAccessor() { __destroy_arr(mFonts, __dt__Q22UI10LayoutFontFv, sizeof(mFonts[0]), FONT_COUNT); }
    void init(const char* folderName);

    nw4r::lyt::MultiArcResourceAccessor mAccessor;
    LayoutResources mResources;                            // 0x01c
    u8 mFonts[FONT_COUNT][sizeof(nw4r::lyt::FontRefLink)]; // 0x028
    char mFolderName[0x40];                                // 0x370
    LayoutResourceAccessor* mPrev;                         // 0x3b0
};
static_assert(sizeof(LayoutResourceAccessor) == 0x3b4);

class LayoutResourceAccessorList {
public:
    LayoutResourceAccessorList();
    ~LayoutResourceAccessorList();
    LayoutResourceAccessor* attach(const char* folderName);

    LayoutResourceAccessor* mTail;
};

// The part of the section that this file needs.
class Section {
public:
    u8 _000[0x390];
    DrawInfo mDrawInfo;                                // 0x390
    MEMAllocator* mLayoutAllocator;                    // 0x3e4
    LayoutResourceAccessorList* mResourceAccessorList; // 0x3e8
};

class SectionMgr {
public:
    static LayoutResourceAccessorList* getResourceAccessorList() {
        return sInstance->mCurSection->mResourceAccessorList;
    }

    static SectionMgr* sInstance;
    Section* mCurSection;
};

class PaneAction;

// Draws one pane of a layout.
class PaneManager {
public:
    PaneManager() : mNext(nullptr) {}
    virtual void draw(DrawInfo* drawInfo) = 0;

    static bool searchPane(Pane* pane, Pane* otherPane);
    static Pane* getParentPane(Pane* pane);
    static void appendToGroup(Group* group, Pane* pane, bool isAny);
    static bool isPaneAndParentsVisible(const Pane* pane);
    static bool isPaneVisible(const Pane* pane);
    static void setTextBoxMessage(TextBox* pane, const MessageGroup& curFileBmgs, const MessageGroup& commonBmgs,
                                  u32 bmgId);
    static void doAction(Pane* pane, PaneAction& action);
    static bool checkForUserInfo(Pane* pane, s32 info) {
        return checkForUserInfo__Q22UI11PaneManagerFPQ34nw4r3lyt4Panec(pane, info);
    }
    static bool checkForUserInfo2(Pane* pane, s32 info);
    static char getNextUserInfo(Pane* pane, s32 info);
    static void convertColorS10ToUT(nw4r::ut::Color& dest, const GXColorS10& source);

    PaneManager* mNext;
    class Initializer;
};

class PicturePaneManager : public PaneManager {
public:
    PicturePaneManager();
    void draw(DrawInfo* drawInfo) override;
    Pane* mPane;
};

class TextPaneHolder : public PaneManager {
public:
    TextPaneHolder();
    void draw(DrawInfo* drawInfo) override;
    Text::PaneHandler* mHandler;
};

class MoviePaneHolder : public PaneManager {
public:
    MoviePaneHolder();
    void draw(DrawInfo* drawInfo) override;
    MoviePaneHandler* mHandler;
};

// All panes of a layout in the order in which they are drawn.
class PaneManagerHolder {
public:
    PaneManagerHolder();
    ~PaneManagerHolder();
    void init(s32 pictureCount, s32 textCount, s32 movieCount);
    void finishInit();
    void insertPicturePane(Pane* pane);
    void insertTextPane(Text::PaneHandler* handler);
    void insertMoviePane(MoviePaneHandler* handler);
    void draw(DrawInfo* drawInfo);
    void insertManager(PaneManager* manager);

    PaneManager* mFirst;
    PaneManager* mLast;
    PicturePaneManager* mPictures;
    TextPaneHolder* mTexts;
    MoviePaneHolder* mMovies;
    s32 mPictureCount;
    s32 mTextCount;
    s32 mMovieCount;
};
static_assert(sizeof(PaneManagerHolder) == 0x20);

// A layout file.
class BaseLayout {
public:
    BaseLayout();
    virtual ~BaseLayout();
    Pane* getPaneByName(const char* paneName) const;
    void createResourceAcccessor(const char* folderName);
    void build(const char* lytName);

    nw4r::lyt::Layout mLayout;          // 0x04
    LayoutResourceAccessor* mResources; // 0x24
};
static_assert(sizeof(BaseLayout) == 0x28);

// Something to do with each pane of a layout.
class PaneAction {
public:
    virtual void operator()(Pane* pane) = 0;
};

class Text::PaneHandler::Initializer : public PaneAction {
public:
    Initializer(Text::PaneHandler* handlers, s32 count) : mHandlers(handlers), mCount(count), mIndex(0) {}
    void operator()(Pane* pane) override;

    Text::PaneHandler* mHandlers;
    s32 mCount;
    s32 mIndex;
};

class MoviePaneHandler::Initializer : public PaneAction {
public:
    Initializer(MoviePaneHandler* handlers, s32 count) : mHandlers(handlers), mCount(count), mIndex(0) {}
    void operator()(Pane* pane) override;

    MoviePaneHandler* mHandlers;
    s32 mCount;
    s32 mIndex;
};

class PaneTypeCounter : public PaneAction {
public:
    PaneTypeCounter() : mPaneCount(0), mTextCount(0), mMovieCount(0) {}
    void operator()(Pane* pane) override;

    s32 mPaneCount; // all panes that can be seen
    s32 mTextCount;
    s32 mMovieCount;
};

class MainLayout;

class PaneManager::Initializer : public PaneAction {
public:
    Initializer(MainLayout* layout, PaneManagerHolder* holder) : mLayout(layout), mHolder(holder) {}
    void operator()(Pane* pane) override;

    MainLayout* mLayout;
    PaneManagerHolder* mHolder;
};

// The layout of a control.
class MainLayout : public BaseLayout {
public:
    MainLayout();
    ~MainLayout() override;
    void createResourceAcccessor(const char* folderName);
    void build(const char* lytName);
    Text::PaneHandler* getTextPaneHandlerByName(const char* paneName) const;
    Text::PaneHandler* getTextPaneHandlerByPane(Pane* pane) const;
    MoviePaneHandler* getMoviePaneHandlerByName(const char* paneName) const;
    MoviePaneHandler* getMoviePaneHandlerByPane(Pane* pane) const;
    void animate();
    void calculateMtx(bool hasParentPane);
    void draw();

    char mLytName[0x41];                      // 0x28
    Text::PaneHandler* mTextPaneHandlerArray; // 0x6c
    mutable s32 mTextPaneCount;               // 0x70, mutable keeps the original order of its reads
    MoviePaneHandler* mMoviePaneHandlerArray; // 0x74
    s32 mMoviePaneCount;                      // 0x78
    PaneManagerHolder mManagerHolder;         // 0x7c
};
static_assert(sizeof(MainLayout) == 0x9c);

// A layout that is only used as a picture.
class PictureLayout : public BaseLayout {
public:
    PictureLayout();
    ~PictureLayout() override;
    void createResourceAcccessor(const char* folderName);
    void build(const char* lytName);
    void setPrevLayout(PictureLayout* prevLayout);
    bool isLinkedToLYT(const char* folderName, const char* lytName);

    char mFolderName[0x41];     // 0x28
    char mLytName[0x41];        // 0x69
    PictureLayout* mPrevLayout; // 0xac
};
static_assert(sizeof(PictureLayout) == 0xb0);

class PictureLayoutList {
public:
    PictureLayoutList();
    ~PictureLayoutList();
    PictureLayout* attach(const char* folderName, const char* lytName);

    PictureLayout* mTail;
};

// True if one of the panes above a pane, or the pane itself, is the other pane.
bool PaneManager::searchPane(Pane* pane, Pane* otherPane) {
    if (pane == otherPane) {
        return true;
    } else {
        Pane* parent = pane->mParent;
        if (parent == nullptr) {
            return false;
        } else {
            return searchPane(parent, otherPane);
        }
    }
}

Pane* PaneManager::getParentPane(Pane* pane) {
    return pane->GetParent();
}

// Adds a pane and all panes below it to a group: either all of them, or only those that can be seen.
void PaneManager::appendToGroup(Group* group, Pane* pane, bool isAny) {
    bool isAdded = isAny;
    if (!isAdded) {
        if (derivedCast<Picture>(pane) != nullptr) {
            isAdded = true;
        } else if (derivedCast<TextBox>(pane) != nullptr) {
            isAdded = true;
        } else if (derivedCast<Window>(pane) != nullptr) {
            isAdded = true;
        }
    }
    if (isAdded) {
        group->AppendPane(pane);
    }
    ChildList& children = getChildList(pane);
    for (ChildList::Iterator it = children.getBeginIter(); it != children.getEndIter(); ++it) {
        appendToGroup(group, &*it, isAny);
    }
}

bool PaneManager::isPaneAndParentsVisible(const Pane* pane) {
    if (!isPaneVisible(pane)) {
        return false;
    }
    const Pane* parent = getParentPane(const_cast<Pane*>(pane));
    if (parent == nullptr) {
        return true;
    }
    return isPaneAndParentsVisible(parent);
}

bool PaneManager::isPaneVisible(const Pane* pane) {
    return pane->IsVisible();
}

// Shows a message that is either in the file of the control or in the file for all menus.
void PaneManager::setTextBoxMessage(TextBox* pane, const MessageGroup& curFileBmgs, const MessageGroup& commonBmgs,
                                    u32 bmgId) {
    const wchar_t* message = nullptr;
    if (*reinterpret_cast<void* const*>(&curFileBmgs) != nullptr) {
        s32 slot = curFileBmgs.getSlot(bmgId);
        message = const_cast<MessageGroup&>(curFileBmgs).getMessage(slot);
    }
    if (message == nullptr) {
        if (*reinterpret_cast<void* const*>(&commonBmgs) != nullptr) {
            s32 slot = commonBmgs.getSlot(bmgId);
            message = const_cast<MessageGroup&>(commonBmgs).getMessage(slot);
        }
    }
    if (message != nullptr) {
        pane->SetString(message);
    } else {
        pane->SetString(L"");
    }
}

// Does something with a pane and all panes below it.
void PaneManager::doAction(Pane* pane, PaneAction& action) {
    action(pane);
    ChildList& children = getChildList(pane);
    for (ChildList::Iterator it = children.getBeginIter(); it != children.getEndIter(); ++it) {
        Pane& child = *it;
        Pane* childPane = &child;
        doAction(childPane, action);
    }
}

// The person who draws a layout can give each pane up to eight letters, for example 'L' for a text that never changes
// and 'M' for a picture that shows a movie.
bool checkForUserInfo__Q22UI11PaneManagerFPQ34nw4r3lyt4Panec(Pane* pane, s32 info) {
    const char* userData = pane->GetUserData();
    for (int i = 0; i < 8; i++) {
        char letter = userData[i];
        if (letter == '\0') {
            return false;
        }
        if (info == letter) {
            return true;
        }
    }
    return false;
}

bool PaneManager::checkForUserInfo2(Pane* pane, s32 info) {
    const char* userData = pane->GetUserData();
    for (int i = 0; i < 8; i++) {
        char letter = userData[i];
        if (letter == '\0') {
            return false;
        }
        if (info == letter) {
            return true;
        }
    }
    return false;
}

// Returns the letter after the given one.
char PaneManager::getNextUserInfo(Pane* pane, s32 info) {
    const char* userData = pane->GetUserData();
    for (int i = 0; i < 7; i++) {
        char letter = userData[i];
        if (letter == '\0') {
            return '\0';
        }
        if (info == letter) {
            return userData[i + 1];
        }
    }
    return '\0';
}

static inline u8 clampColor(s32 value) { return value < 0 ? 0 : value > 255 ? 255 : value; }

void PaneManager::convertColorS10ToUT(nw4r::ut::Color& dest, const GXColorS10& source) {
    GXColor color;
    color.r = clampColor(source.r);
    color.g = clampColor(source.g);
    color.b = clampColor(source.b);
    color.a = clampColor(source.a);
    dest = *reinterpret_cast<u32*>(&color);
}

PaneManagerHolder::PaneManagerHolder()
    : mFirst(nullptr), mLast(nullptr), mPictures(nullptr), mTexts(nullptr), mMovies(nullptr), mPictureCount(0),
      mTextCount(0), mMovieCount(0) {}

PaneManagerHolder::~PaneManagerHolder() {
    delete[] mPictures;
    delete[] mTexts;
    delete[] mMovies;
}

void PaneManagerHolder::init(s32 pictureCount, s32 textCount, s32 movieCount) {
    if (pictureCount > 0) {
        mPictures = new PicturePaneManager[pictureCount];
    }
    if (textCount > 0) {
        mTexts = new TextPaneHolder[textCount];
    }
    if (movieCount > 0) {
        mMovies = new MoviePaneHolder[movieCount];
    }
    mPictureCount = 0;
    mTextCount = 0;
    mMovieCount = 0;
}

PicturePaneManager::PicturePaneManager() : mPane(nullptr) {}

TextPaneHolder::TextPaneHolder() : mHandler(nullptr) {}

MoviePaneHolder::MoviePaneHolder() : mHandler(nullptr) {}

void PaneManagerHolder::finishInit() {}

void PaneManagerHolder::insertPicturePane(Pane* pane) {
    PicturePaneManager* manager = &mPictures[mPictureCount];
    manager->mPane = pane;
    insertManager(manager);
    mPictureCount++;
}

void PaneManagerHolder::insertTextPane(Text::PaneHandler* handler) {
    TextPaneHolder* manager = &mTexts[mTextCount];
    manager->mHandler = handler;
    insertManager(manager);
    mTextCount++;
}

void PaneManagerHolder::insertMoviePane(MoviePaneHandler* handler) {
    MoviePaneHolder* manager = &mMovies[mMovieCount];
    manager->mHandler = handler;
    insertManager(manager);
    mMovieCount++;
}

void PaneManagerHolder::draw(DrawInfo* drawInfo) {
    for (PaneManager* manager = mFirst; manager != nullptr; manager = manager->mNext) {
        manager->draw(drawInfo);
    }
}

void PicturePaneManager::draw(DrawInfo* drawInfo) {
    if (isPaneAndParentsVisible(mPane)) {
        mPane->DrawSelf(*drawInfo);
    }
}

void TextPaneHolder::draw(DrawInfo* drawInfo) {
    if (isPaneAndParentsVisible(mHandler->mPane)) {
        mHandler->draw(*drawInfo);
    }
}

void MoviePaneHolder::draw(DrawInfo* drawInfo) {
    if (isPaneAndParentsVisible(mHandler->mPane)) {
        mHandler->draw(*drawInfo);
    }
}

void PaneManagerHolder::insertManager(PaneManager* manager) {
    manager->mNext = nullptr;
    if (mFirst == nullptr) {
        mFirst = manager;
        mLast = manager;
    } else {
        mLast->mNext = manager;
        mLast = manager;
    }
}

BaseLayout::BaseLayout() : mResources(nullptr) {}

BaseLayout::~BaseLayout() {}

Pane* BaseLayout::getPaneByName(const char* paneName) const {
    return mLayout.GetRootPane()->FindPaneByName(paneName, true);
}

void BaseLayout::createResourceAcccessor(const char* folderName) {
    mResources = SectionMgr::getResourceAccessorList()->attach(folderName);
}

void BaseLayout::build(const char* lytName) {
    char fileName[0x40 + sizeof(".brlyt")];
    sprintf(fileName, "%s.brlyt", lytName);
    void* file = mResources->mAccessor.GetResource('blyt', fileName);
    mLayout.Build(file, &mResources->mAccessor);
}

MainLayout::MainLayout()
    : mTextPaneHandlerArray(nullptr), mTextPaneCount(0), mMoviePaneHandlerArray(nullptr), mMoviePaneCount(0) {
    mLytName[0] = '\0';
}

MainLayout::~MainLayout() {
    delete[] mTextPaneHandlerArray;
}

void MainLayout::createResourceAcccessor(const char* folderName) {
    BaseLayout::createResourceAcccessor(folderName);
}

void MainLayout::build(const char* lytName) {
    BaseLayout::build(lytName);
    strncpy(mLytName, lytName, sizeof(mLytName) - 1);
    mLytName[sizeof(mLytName) - 1] = '\0';

    PaneTypeCounter counter;
    PaneManager::doAction(mLayout.GetRootPane(), counter);
    mTextPaneCount = counter.mTextCount;
    mMoviePaneCount = counter.mMovieCount;
    s32 pictureCount = counter.mPaneCount - mTextPaneCount - mMoviePaneCount;
    if (mTextPaneCount > 0) {
        mTextPaneHandlerArray = new Text::PaneHandler[mTextPaneCount];
        Text::PaneHandler::Initializer initializer(mTextPaneHandlerArray, mTextPaneCount);
        PaneManager::doAction(mLayout.GetRootPane(), initializer);
    }
    if (mMoviePaneCount > 0) {
        mMoviePaneHandlerArray = new MoviePaneHandler[mMoviePaneCount];
        MoviePaneHandler::Initializer initializer(mMoviePaneHandlerArray, mMoviePaneCount);
        PaneManager::doAction(mLayout.GetRootPane(), initializer);
    }
    mManagerHolder.init(pictureCount, mTextPaneCount, mMoviePaneCount);
    PaneManager::Initializer initializer(this, &mManagerHolder);
    PaneManager::doAction(mLayout.GetRootPane(), initializer);
}

Text::PaneHandler* MainLayout::getTextPaneHandlerByName(const char* paneName) const {
    Text::PaneHandler* const& handlers = mTextPaneHandlerArray;
    for (int i = 0; i < mTextPaneCount; i++) {
        if (strcmp(handlers[i].mPane->GetName(), paneName) == 0) {
            return &handlers[i];
        }
    }
    return nullptr;
}

Text::PaneHandler* MainLayout::getTextPaneHandlerByPane(Pane* pane) const {
    Text::PaneHandler* const& handlers = mTextPaneHandlerArray;
    for (int i = 0; i < mTextPaneCount; i++) {
        if (handlers[i].mPane == pane) {
            return &handlers[i];
        }
    }
    return nullptr;
}

MoviePaneHandler* MainLayout::getMoviePaneHandlerByName(const char* paneName) const {
    MoviePaneHandler* const& handlers = mMoviePaneHandlerArray;
    for (int i = 0; i < mMoviePaneCount; i++) {
        if (strcmp(handlers[i].mPane->GetName(), paneName) == 0) {
            return &handlers[i];
        }
    }
    return nullptr;
}

MoviePaneHandler* MainLayout::getMoviePaneHandlerByPane(Pane* pane) const {
    MoviePaneHandler* const& handlers = mMoviePaneHandlerArray;
    for (int i = 0; i < mMoviePaneCount; i++) {
        if (handlers[i].mPane == pane) {
            return &handlers[i];
        }
    }
    return nullptr;
}

void MainLayout::animate() {
    mLayout.Animate(1);
}

void MainLayout::calculateMtx(bool hasParentPane) {
    const DrawInfo& drawInfo = SectionMgr::sInstance->mCurSection->mDrawInfo;
    if (hasParentPane) {
        ChildList& children = getChildList(mLayout.GetRootPane());
        for (ChildList::Iterator it = children.getBeginIter(); it != children.getEndIter(); ++it) {
            it->CalculateMtx(drawInfo);
        }
    } else {
        mLayout.CalculateMtx(drawInfo);
    }
}

void MainLayout::draw() {
    DrawInfo* drawInfo = &SectionMgr::sInstance->mCurSection->mDrawInfo;
    mManagerHolder.draw(drawInfo);
}

void Text::PaneHandler::Initializer::operator()(Pane* pane) {
    TextBox* textBox = derivedCast<TextBox>(pane);
    if (textBox != nullptr && !PaneManager::checkForUserInfo(pane, 'L')) {
        mHandlers[mIndex].init(textBox);
        mIndex++;
    }
}

void MoviePaneHandler::Initializer::operator()(Pane* pane) {
    Picture* picture = derivedCast<Picture>(pane);
    if (picture != nullptr && PaneManager::checkForUserInfo(pane, 'M')) {
        mHandlers[mIndex].init(*picture);
        mIndex++;
    }
}

void PaneTypeCounter::operator()(Pane* pane) {
    if (derivedCast<TextBox>(pane) != nullptr) {
        if (!PaneManager::checkForUserInfo(pane, 'L')) {
            mTextCount++;
        }
        mPaneCount++;
    } else if (derivedCast<Picture>(pane) != nullptr) {
        if (PaneManager::checkForUserInfo(pane, 'M')) {
            mMovieCount++;
        }
        mPaneCount++;
    } else if (derivedCast<Window>(pane) != nullptr) {
        mPaneCount++;
    }
}

void PaneManager::Initializer::operator()(Pane* pane) {
    if (TextBox* textBox = derivedCast<TextBox>(pane)) {
        if (!checkForUserInfo(pane, 'L')) {
            mHolder->insertTextPane(mLayout->getTextPaneHandlerByPane(textBox));
        } else {
            mHolder->insertPicturePane(pane);
        }
    } else if (Picture* picture = derivedCast<Picture>(pane)) {
        if (checkForUserInfo(pane, 'M')) {
            mHolder->insertMoviePane(mLayout->getMoviePaneHandlerByPane(picture));
        } else {
            mHolder->insertPicturePane(pane);
        }
    } else if (derivedCast<Window>(pane) != nullptr) {
        mHolder->insertPicturePane(pane);
    }
}

PictureLayout::PictureLayout() : mFolderName(), mLytName(), mPrevLayout(nullptr) {}

PictureLayout::~PictureLayout() {}

void PictureLayout::createResourceAcccessor(const char* folderName) {
    BaseLayout::createResourceAcccessor(folderName);
    strncpy(mFolderName, folderName, sizeof(mFolderName) - 1);
}

void PictureLayout::build(const char* lytName) {
    BaseLayout::build(lytName);
    strncpy(mLytName, lytName, sizeof(mLytName) - 1);
}

void PictureLayout::setPrevLayout(PictureLayout* prevLayout) {
    mPrevLayout = prevLayout;
}

bool PictureLayout::isLinkedToLYT(const char* folderName, const char* lytName) {
    bool isLinked = false;
    if (strcmp(mFolderName, folderName) == 0 && strcmp(mLytName, lytName) == 0) {
        isLinked = true;
    }
    return isLinked;
}

PictureLayoutList::PictureLayoutList() : mTail(nullptr) {}

PictureLayoutList::~PictureLayoutList() {
    PictureLayout* next = mTail;
    while (next != nullptr) {
        PictureLayout* layout = next;
        next = next->mPrevLayout;
        delete layout;
    }
}

// Returns a layout, which is loaded if this is the first time that it is needed.
PictureLayout* PictureLayoutList::attach(const char* folderName, const char* lytName) {
    for (PictureLayout* it = mTail; it != nullptr; it = it->mPrevLayout) {
        if (it->isLinkedToLYT(folderName, lytName)) {
            return it;
        }
    }
    PictureLayout* layout = new PictureLayout;
    layout->createResourceAcccessor(folderName);
    layout->build(lytName);
    layout->setPrevLayout(mTail);
    mTail = layout;
    return layout;
}

LayoutResourceAccessorList::LayoutResourceAccessorList() : mTail(nullptr) {}

LayoutResourceAccessorList::~LayoutResourceAccessorList() {
    LayoutResourceAccessor* next = mTail;
    while (next != nullptr) {
        LayoutResourceAccessor* accessor = next;
        next = next->mPrev;
        delete accessor;
    }
}

// The destructors of the classes that make up the link of a font.
class LayoutFont {
public:
    ~LayoutFont();
};
class LayoutFontList {
public:
    ~LayoutFontList();
};
class LayoutResourceList {
public:
    ~LayoutResourceList();
};

LayoutFont::~LayoutFont() {}

LayoutFontList::~LayoutFontList() {}

LayoutResourceList::~LayoutResourceList() {}

LayoutResources::~LayoutResources() {
    if (mArchiveCount != 0) {
        delete[] mLinks;
    }
}

LayoutResourceLink::~LayoutResourceLink() {}

// Returns the accessor for a folder, which is created if this is the first layout from it.
LayoutResourceAccessor* LayoutResourceAccessorList::attach(const char* folderName) {
    for (LayoutResourceAccessor* it = mTail; it != nullptr; it = it->mPrev) {
        if (strcmp(it->mFolderName, folderName) == 0) {
            return it;
        }
    }
    LayoutResourceAccessor* accessor = new LayoutResourceAccessor;
    accessor->init(folderName);
    accessor->mPrev = mTail;
    mTail = accessor;
    return accessor;
}

void LayoutResourceAccessor::init(const char* folderName) {
    strncpy(mFolderName, folderName, sizeof(mFolderName));
    EGG::Heap* heap = getLayoutHeap();
    mResources.allocate(heap, ResourceManager::getInstance()->getMenuArchiveCount());
    ResourceManager::getInstance()->attatchLayoutDir(this, folderName,
                                                     reinterpret_cast< ::System::Whatever2*>(&mResources), false);
    for (int i = 0; i < FONT_COUNT; i++) {
        nw4r::lyt::FontRefLink* link = reinterpret_cast<nw4r::lyt::FontRefLink*>(mFonts[i]);
        link->Set(getFontName(i), getFont(i));
        mAccessor.AttachFont(link);
    }
}

LayoutResourceLink::LayoutResourceLink() {}

// The archive of a link.
class LayoutResourceHandle {
public:
    LayoutResourceHandle();
    ~LayoutResourceHandle();
};

LayoutResourceHandle::LayoutResourceHandle() {}

LayoutResourceHandle::~LayoutResourceHandle() {}

} // namespace UI
