#include <rk_types.h>
#include <egg/core/eggHeap.hpp>
#include <system/GameScene.hpp>
#include <ui/mii/MiiGroup.hpp>
#include <ui/text/Glyph.hpp>
#include <ui/text/Text.hpp>

using nw4r::lyt::Pane;
using nw4r::lyt::TextBox;
using System::GameScene;
using UI::MiiGroup;
using UI::Text::GlobalHandler;
using UI::Text::GlyphParams;
using UI::Text::GlyphUnicodeExternal;
using UI::Text::Info;
using UI::Text::PaneHandler;

namespace UI {
class PaneManager {
public:
    static s8 getNextUserInfo(Pane* pane, s32 tag);
};
} // namespace UI

extern "C" {
struct GlobalHandlerObject { ~GlobalHandlerObject() {} };
struct TimerObject { ~TimerObject() {} };
GlobalHandlerObject* lbl_1_bss_4500;
u32* sSectionDuration__Q32UI4Text3Mgr;
MiiGroup* lbl_1_bss_4508;
signed char lbl_1_bss_450C;
extern void* __construct_new_array(void*, void (*)(void*), void (*)(void*, s32), u32, u32);
extern void __destroy_new_array(void*, void (*)(void*, s32));
extern void GlyphParams_construct(void*);
extern void GlyphParams_destroy(void*, s32);
extern void GlyphUnicodeExternal_construct(void*);
extern void GlyphUnicodeExternal_destroy(void*, s32);
extern u16 GetStringBufferLength__Q34nw4r3lyt7TextBoxCFv(const TextBox*);
extern GameScene* getGameScene();
}

namespace UI {
namespace Text {

Info::Info() {
    for (s32 i = 0; i < 9; i++) {
        mIntToPass[i] = 0;
        mBmgToPass[i] = 0;
        mMiis[i] = 0;
        mLicenseId[i] = 0;
        mPlayerId[i] = -1;
        mStrings[i] = 0;
    }
    mUseColoredBorder = false;
}

PaneHandler::PaneHandler() {
    mPane = 0;
    mGlyphArray = 0;
    mStringBufferLength = 0;
    mExtraUnicodeGlyphs = 0;
    mExtraUnicodeCharCount = 0;
}

PaneHandler::~PaneHandler() {
    __destroy_new_array(mGlyphArray, GlyphParams_destroy);
    __destroy_new_array(mExtraUnicodeGlyphs, GlyphUnicodeExternal_destroy);
}

void Mgr::createInstance() {
    GameScene* scene = getGameScene();
    GlobalHandler* handler = static_cast<GlobalHandler*>(operator new(sizeof(GlobalHandler), scene->getStructHeap(1), 4));
    if (handler != 0) handler->mIsSetUp = false;
    lbl_1_bss_4500 = reinterpret_cast<GlobalHandlerObject*>(handler);
    u32* q = static_cast<u32*>(operator new(4));
    if (q != 0) *q = 0;
    sSectionDuration__Q32UI4Text3Mgr = q;
    lbl_1_bss_4508 = new MiiGroup();
    GameScene* scene2 = getGameScene();
    lbl_1_bss_4508->init(1, 0, scene2->getStructHeap(1));
}

void Mgr::destroyInstance() {
    delete lbl_1_bss_4500;
    delete reinterpret_cast<TimerObject*>(sSectionDuration__Q32UI4Text3Mgr);
    delete lbl_1_bss_4508;
    lbl_1_bss_4500 = 0;
    sSectionDuration__Q32UI4Text3Mgr = 0;
    lbl_1_bss_4508 = 0;
}

void PaneHandler::init(TextBox* pane) {
    mPane = pane;
    mStringBufferLength = GetStringBufferLength__Q34nw4r3lyt7TextBoxCFv(pane);
    s8 c = UI::PaneManager::getNextUserInfo(pane, 'A');
    bool isDigit = (c >= '0' && c <= '9') ? true : false;
    u32 n = isDigit ? (c - '0') : 0;
    mExtraUnicodeCharCount = n;
    if (mStringBufferLength + n > 0x200u) {
        mStringBufferLength = 0x200 - n;
    }
    if (mStringBufferLength != 0) {
        mGlyphArray = static_cast<GlyphParams*>(
            __construct_new_array(operator new[](mStringBufferLength * sizeof(GlyphParams) + 0x10),
                                  GlyphParams_construct, GlyphParams_destroy, sizeof(GlyphParams), mStringBufferLength));
    }
    if (mExtraUnicodeCharCount != 0) {
        mExtraUnicodeGlyphs = static_cast<GlyphUnicodeExternal*>(
            __construct_new_array(operator new[](mExtraUnicodeCharCount * sizeof(GlyphUnicodeExternal) + 0x10),
                                  GlyphUnicodeExternal_construct, GlyphUnicodeExternal_destroy, sizeof(GlyphUnicodeExternal), mExtraUnicodeCharCount));
    }
    mCurGlyphCount = 0;
    mCurExternalUnicodeGlyphCount = 0;
}

} // namespace Text
} // namespace UI
