#include "nw4r/lyt/lyt_textBox.h"

#include "nw4r/lyt/lyt_drawInfo.h"
#include "nw4r/lyt/lyt_layout.h"
#include "nw4r/lyt/lyt_material.h"
#include "nw4r/ut.h" // IWYU pragma: export
#include "wstring.h"

namespace nw4r {
namespace lyt {

NW4R_UT_RTTI_DEF_DERIVED(TextBox, Pane);

namespace {
inline void ReverseYAxis(math::MTX34 *pMtx) {
    // Based on impl in LoadMtx
    pMtx->_01 = -pMtx->_01;
    pMtx->_11 = -pMtx->_11;
    pMtx->_21 = -pMtx->_21;
}

inline u8 ClampColor(s16 colVal) {
    // The CLAMP macro was reversed for this -_-
    return colVal < 0 ? 0 : (colVal > 0xFF ? 0xFF : colVal);
}

// The TEV colors are 8 byte aligned on the stack
struct AlignedColorS10 : public GXColorS10 {
    AlignedColorS10(const GXColorS10 &color) : GXColorS10(color) {}
} ALIGN_DECL(8);

inline ut::Color GetColor(const AlignedColorS10 &src) {
    u32 color;
    GXColor &dst = reinterpret_cast<GXColor &>(color);
    dst.r = ClampColor(src.r);
    dst.g = ClampColor(src.g);
    dst.b = ClampColor(src.b);
    dst.a = ClampColor(src.a);
    return dst;
}

template <typename T>
int CalcLineRectImpl(
    ut::Rect *pRect, ut::TextWriterBase<T> *pTextWriter, const T *str, int length, f32 maxWidth, bool *pbOver
) {
    ut::PrintContext<T> context = {pTextWriter, str, 0.0f, 0.0f, 0};
    f32 x = 0.0f;

    const ut::Font *font = pTextWriter->GetFont();
    bool bCharSpace = false;
    ut::CharStrmReader reader = font->GetCharStrmReader();

    const T *prStrPos = (const T *)reader.GetCurrentPos();

    pRect->left = 0.0f;
    pRect->right = 0.0f;
    pRect->top = ut::Min(0.0f, pTextWriter->GetLineHeight());
    pRect->bottom = ut::Max(0.0f, pTextWriter->GetLineHeight());

    *pbOver = false;

    reader.Set(str);
    ut::Rect prMaxRect = *pRect;
    u16 code = reader.Next();
    while (((const T *)reader.GetCurrentPos() - str) <= length) {
        if (code < ' ') {
            ut::Operation operation;
            ut::Rect rect(x, 0.0f, 0.0f, 0.0f);

            context.str = (const T *)reader.GetCurrentPos();
            context.flags = !bCharSpace;

            pTextWriter->SetCursorX(x);
            operation = pTextWriter->GetTagProcessor()->CalcRect(&rect, code, &context);
            reader.Set(context.str);

            pRect->left = ut::Min(pRect->left, rect.left);
            pRect->top = ut::Min(pRect->top, rect.top);
            pRect->right = ut::Max(pRect->right, rect.right);
            pRect->bottom = ut::Max(pRect->bottom, rect.bottom);

            x = pTextWriter->GetCursorX();

            if (pRect->GetWidth() > maxWidth) {
                *pbOver = true;
                break;
            }
            if (operation == ut::OPERATION_END_DRAW) {
                return length;
            } else if (operation == ut::OPERATION_NO_CHAR_SPACE) {
                bCharSpace = false;
            } else if (operation == ut::OPERATION_CHAR_SPACE) {
                bCharSpace = true;
            } else if (operation == ut::OPERATION_NEXT_LINE) {
                break;
            }

        } else {
            if (bCharSpace) {
                x += pTextWriter->GetCharSpace();
            }
            bCharSpace = true;
            if (pTextWriter->IsWidthFixed()) {
                x += pTextWriter->GetFixedWidth();
            } else {
                x += pTextWriter->GetFont()->GetCharWidth(code) * pTextWriter->GetScaleH();
            }
            pRect->left = ut::Min(pRect->left, x);
            pRect->right = ut::Max(pRect->right, x);

            if (pRect->GetWidth() > maxWidth) {
                *pbOver = true;
                break;
            }
        }
        prStrPos = (const T *)reader.GetCurrentPos();
        code = reader.Next();
        prMaxRect = *pRect;
    }

    if (*pbOver) {
        if (prStrPos) {
            *pRect = prMaxRect;
            return (prStrPos - str);
        }
    }
    return ((const T *)reader.GetCurrentPos() - str);
}
template <typename T>
inline int CalcLineStrNum(
    f32 *pWidth, ut::TextWriterBase<T> *pTextWriter, const T *str, int length, f32 maxWidth, bool *pbOver
) {
    ut::Rect rect;
    ut::TextWriterBase<T> myCopy = *pTextWriter;
    myCopy.SetCursor(0.0f, 0.0f);
    int ret = CalcLineRectImpl(&rect, &myCopy, str, length, maxWidth, pbOver);

    *pWidth = rect.GetWidth();
    return ret;
}

template <typename CharT>
void CalcStringRectImpl(ut::Rect* pRect, ut::TextWriterBase<CharT> writer,
                        const CharT* pStr, int length, f32 maxWidth) {
    int remain = length;
    const CharT* pos = pStr;

    pRect->left = 0.0f;
    pRect->right = 0.0f;
    pRect->top = 0.0f;
    pRect->bottom = 0.0f;
    writer.SetCursor(0.0f, 0.0f);

    do {
        ut::Rect rect __attribute__((aligned(8)));
        bool bOver;
        int len =
            CalcLineRectImpl(&rect, &writer, pos, remain, maxWidth, &bOver);
        if (bOver) {
            CalcLineRectImpl(&rect, &writer, L"\n", 1, maxWidth, &bOver);
        }
        pos += len;
        remain -= len;

        pRect->left = ut::Min(pRect->left, rect.left);
        pRect->top = ut::Min(pRect->top, rect.top);
        pRect->right = ut::Max(pRect->right, rect.right);
        pRect->bottom = ut::Max(pRect->bottom, rect.bottom);
    } while (remain > 0);
}

} // namespace

// Colors are copied byte by byte here, unlike in the templates above.
#pragma legacy_struct_alignment on

TextBox::TextBox(const res::TextBox *pBlock, const ResBlockSet &resBlockSet)
    : Pane(pBlock), mTextColors(), mFontSize() {
    u16 allocStrBufferLen = pBlock->textBufBytes / 2;
    if (allocStrBufferLen > 0) {
        allocStrBufferLen -= 1;
    }
    Init(allocStrBufferLen);
    if (pBlock->textStrBytes >= 2 && mTextBuf) {
        u16 resStringLen = pBlock->textStrBytes / 2 - 1;
        const wchar_t *pBlockText = detail::ConvertOffsToPtr<wchar_t>(pBlock, pBlock->textStrOffset);
        SetString(pBlockText, 0, resStringLen);
    }
    mTextColors[0] = pBlock->textCols[0];
    mTextColors[1] = pBlock->textCols[1];
    mFontSize = pBlock->fontSize;
    mTextPosition = pBlock->textPosition;
    mBits.textAlignment = pBlock->textAlignment;
    mCharSpace = pBlock->charSpace;
    mLineSpace = pBlock->lineSpace;

    int i = pBlock->fontIdx;
    const res::Font *const fonts = detail::ConvertOffsToPtr<res::Font>(resBlockSet.pFontList, sizeof(res::FontList));
    const char *const fontName = detail::ConvertOffsToPtr<char>(fonts, fonts[i].nameStrOffset);
    ut::Font *pFont = resBlockSet.pResAccessor->GetFont(fontName);
    if (pFont) {
        mpFont = pFont;
    } else {
        void *fontRes = resBlockSet.pResAccessor->GetResource('font', fontName, nullptr);
        if (fontRes) {
            ut::ResFont *pResFont = Layout::NewObj<ut::ResFont>();
            if (pResFont) {
                pResFont->SetResource(fontRes);
                mpFont = pResFont;
                mBits.bAllocFont = true;
            }
        }
    }
    const u32 *const matOffsTbl = detail::ConvertOffsToPtr<u32>(resBlockSet.pMaterialList, sizeof(res::MaterialList));
    const res::Material *const pResMaterial =
        detail::ConvertOffsToPtr<res::Material>(resBlockSet.pMaterialList, matOffsTbl[pBlock->materialIdx]);
    mpMaterial = Layout::NewObj<Material>(pResMaterial, resBlockSet);
}

inline void TextBox::Init(u16 allocStrLen) {
    mTextBuf = nullptr;
    mTextBufBytes = 0;
    mTextLen = 0;
    mpFont = nullptr;
    mFontSize = Size(0.0f, 0.0f);
    mLineSpace = 0.0f;
    mCharSpace = 0.0f;
    mpTagProcessor = nullptr;
    SetTextPositionH(1);
    SetTextPositionV(1);
    memset(&mBits, 0, sizeof(mBits));
    if (allocStrLen != 0) {
        AllocStringBuffer(allocStrLen);
    }
}

TextBox::~TextBox() {
    SetFont(nullptr);
    if (mpMaterial && !mpMaterial->IsUserAllocated()) {
        Layout::DeleteObj(mpMaterial);
        mpMaterial = nullptr;
    }
    FreeStringBuffer();
}

ut::Color TextBox::GetVtxColor(u32 idx) const {
    return GetTextColor(idx);
}

void TextBox::SetVtxColor(u32 idx, ut::Color value) {
    SetTextColor(idx / 2, value);
}

u8 TextBox::GetVtxColorElement(u32 idx) const {
    return ((u8 *)mTextColors)[((idx / 2) & ~3) + (idx & 3)];
}

void TextBox::SetVtxColorElement(u32 idx, u8 value) {
    ((u8 *)mTextColors)[((idx / 2) & ~3) + (idx & 3)] = value;
}

void TextBox::DrawSelf(const DrawInfo &drawInfo) {
    if (!mTextBuf || !mpFont || !mpMaterial) {
        return;
    }
    LoadMtx(drawInfo);
    ut::TextWriterBase<wchar_t> writer;
    ut::Rect textRect = GetTextDrawRect(&writer);
    ut::Color topCol = detail::MultipleAlpha(mTextColors[0], mGlbAlpha);
    ut::Color btmCol = detail::MultipleAlpha(mTextColors[1], mGlbAlpha);
    writer.SetGradationMode(topCol != btmCol ? ut::CharWriter::GRADMODE_V : ut::CharWriter::GRADMODE_NONE);
    writer.SetTextColor(topCol, btmCol);

    ut::Color minCol = GetColor(mpMaterial->GetTevColor(0));
    ut::Color maxCol = GetColor(mpMaterial->GetTevColor(1));
    writer.SetColorMapping(minCol, maxCol);
    writer.SetupGX();
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    f32 hMag = GetTextAlignMag();

    const wchar_t *strPos = mTextBuf;
    writer.SetCursor(textRect.left, -textRect.top);
    f32 texWidth = textRect.GetWidth();
    int remain = mTextLen;

    while (remain > 0) {
        bool bOver;
        f32 lineWidth;
        int lineStrNum = CalcLineStrNum(&lineWidth, &writer, strPos, remain, mSize.width, &bOver);
        f32 textPosX = textRect.left + hMag * (texWidth - lineWidth);
        writer.SetCursorX(textPosX);
        writer.PrintMutable(strPos, lineStrNum);
        if (bOver) {
            writer.PrintMutable(L"\n", 1);
        }
        strPos += lineStrNum;
        remain -= lineStrNum;
    }
}

#pragma auto_inline off
} // namespace lyt

namespace ut {

CharStrmReader Font::GetCharStrmReader() const {
    CharStrmReader reader(mReadFunc);
    return reader;
}

} // namespace ut

namespace lyt {
#pragma auto_inline reset

u16 TextBox::GetStringBufferLength() const {
    if (mTextBufBytes == 0) {
        return 0;
    }
    return mTextBufBytes / sizeof(wchar_t) - 1;
}

void TextBox::AllocStringBuffer(u16 minLen) {
    if (minLen == 0) {
        return;
    }

    u32 allocLen = minLen;
    u32 texBufBytes = (minLen + 1) * sizeof(wchar_t);

    if (texBufBytes > mTextBufBytes) {
        FreeStringBuffer();
        mTextBuf = Layout::NewArray<wchar_t>(allocLen + 1);
        if (mTextBuf) {
            mTextBufBytes = texBufBytes;
        }
    }
}

void TextBox::FreeStringBuffer() {
    if (mTextBuf) {
        Layout::DeletePrimArray(mTextBuf);
        mTextBuf = nullptr;
        mTextBufBytes = 0;
    }
}

u16 TextBox::SetString(const wchar_t *str, u16 dstIdx) {
    return SetStringImpl(str, dstIdx, wcslen(str));
}

u16 TextBox::SetString(const wchar_t *str, u16 dstIdx, u16 strLen) {
    return SetStringImpl(str, dstIdx, strLen);
}

inline u16 TextBox::SetStringImpl(const wchar_t *str, u16 dstIdx, u32 strLen) {
    if (!mTextBuf) {
        return 0;
    }
    u16 bufLen = GetStringBufferLength();
    if (dstIdx >= bufLen) {
        return 0;
    }
    u32 cpLen = ut::Min<u32>(strLen, bufLen - dstIdx);
    memcpy(&mTextBuf[dstIdx], str, cpLen * sizeof(wchar_t));
    mTextLen = dstIdx + cpLen;
    mTextBuf[mTextLen] = L'\0';
    return cpLen;
}

inline void TextBox::SetFont(const ut::Font *pFont) {
    if (mBits.bAllocFont) {
        Layout::DeleteObj(const_cast<ut::Font *>(mpFont));
        mBits.bAllocFont = false;
    }
    mpFont = pFont;
    if (mpFont) {
        SetFontSize(Size(mpFont->GetWidth(), mpFont->GetHeight()));
    } else {
        SetFontSize(Size(0.0f, 0.0f));
    }
}

void TextBox::LoadMtx(const DrawInfo &drawInfo) {
    math::MTX34 mtx;
    if (drawInfo.IsMultipleViewMtxOnDraw()) {
        MTXConcat(drawInfo.GetViewMtx(), mGlbMtx, mtx);
    } else {
        MTXCopy(mGlbMtx, mtx);
    }

    ReverseYAxis(&mtx);

    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
}

// BBA map failed me here xD, probably different impl
ut::Rect TextBox::GetTextDrawRect(ut::TextWriterBase<wchar_t> *pWriter) const {
    ut::Rect textRect;
    pWriter->SetCursor(0.0f, 0.0f);
    pWriter->SetFont(*mpFont);
    pWriter->SetFontSize(mFontSize.width, mFontSize.height);
    pWriter->SetLineSpace(mLineSpace);
    pWriter->SetCharSpace(mCharSpace);
    if (mpTagProcessor) {
        pWriter->SetTagProcessor(mpTagProcessor);
    }
    f32 maxWidth = mSize.width;
    int len = mTextLen;
    const wchar_t *str = mTextBuf;
    CalcStringRectImpl(&textRect, *pWriter, str, len, maxWidth);

    Size textSize(textRect.GetWidth(), textRect.GetHeight());
    math::VEC2 ltPos = GetVtxPos();

    // Adjust for Alignment (left, center, right)
    ltPos.x += (mSize.width - textSize.width) * GetTextMagH();
    ltPos.y -= (mSize.height - textSize.height) * GetTextMagV();

    // Apply the new pos
    textRect.left = ltPos.x;
    textRect.top = ltPos.y;
    textRect.right = ltPos.x + textSize.width;
    textRect.bottom = ltPos.y - textSize.height;

    return textRect;
}

inline f32 TextBox::GetTextMagH() const {
    switch (GetTextPositionH()) {
        default: return 0.0f;
        case 1:  return 0.5f;
        case 2:  return 1.0f;
    }
}

inline f32 TextBox::GetTextMagV() const {
    switch (GetTextPositionV()) {
        default: return 0.0f;
        case 1:  return 0.5f;
        case 2:  return 1.0f;
    }
}

inline f32 TextBox::GetTextAlignMag() const {
    switch (mBits.textAlignment) {
        default: return GetTextMagH();
        case 1:  return 0.0f;
        case 2:  return 0.5f;
        case 3:  return 1.0f;
    }
}

#pragma legacy_struct_alignment reset

} // namespace lyt
} // namespace nw4r
