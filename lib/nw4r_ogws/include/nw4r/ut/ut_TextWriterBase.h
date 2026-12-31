#ifndef NW4R_UT_TEXT_WRITER_BASE_H
#define NW4R_UT_TEXT_WRITER_BASE_H
#include <nw4r/types_nw4r.h>

#include <nw4r/math.h>
#include <nw4r/ut/ut_CharWriter.h>
#include <nw4r/ut/ut_TagProcessorBase.h>

#include <cstdio>
#include <cstring>
#include <cwchar>

namespace nw4r {
namespace ut {

template <typename T> class TextWriterBase : public CharWriter {
public:
    typedef TagProcessorBase<T> TagProcessorType;

public:
    enum DrawFlag {
        // Align text lines
        DRAWFLAG_ALIGN_TEXT_BASELINE = 0,
        DRAWFLAG_ALIGN_TEXT_CENTER = (1 << 0),
        DRAWFLAG_ALIGN_TEXT_RIGHT = (1 << 1),

        // Align text block (horizontal)
        DRAWFLAG_ALIGN_H_BASELINE = 0,
        DRAWFLAG_ALIGN_H_CENTER = (1 << 4),
        DRAWFLAG_ALIGN_H_RIGHT = (1 << 5),

        // Align text block (vertical)
        DRAWFLAG_ALIGN_V_BASELINE = 0,
        DRAWFLAG_ALIGN_V_CENTER = (1 << 8),
        DRAWFLAG_ALIGN_V_TOP = (1 << 9),

        // Mask constants
        DRAWFLAG_MASK_ALIGN_TEXT = DRAWFLAG_ALIGN_TEXT_BASELINE |
                                   DRAWFLAG_ALIGN_TEXT_CENTER |
                                   DRAWFLAG_ALIGN_TEXT_RIGHT,

        DRAWFLAG_MASK_ALIGN_H = DRAWFLAG_ALIGN_H_BASELINE |
                                DRAWFLAG_ALIGN_H_CENTER |
                                DRAWFLAG_ALIGN_H_RIGHT,

        DRAWFLAG_MASK_ALIGN_V = DRAWFLAG_ALIGN_V_BASELINE |
                                DRAWFLAG_ALIGN_V_CENTER | DRAWFLAG_ALIGN_V_TOP,
    };

public:
    TextWriterBase();
    ~TextWriterBase();

#ifdef NW4HBM_MKW
    f32 GetLineHeight() const;

    void SetLineSpace(f32 space);
    f32 GetLineSpace() const {
        return mLineSpace;
    }

    void SetCharSpace(f32 space);
    f32 GetCharSpace() const;

    void SetTabWidth(int width) {
        mTabWidth = width;
    }
    int GetTabWidth() const;

    u32 GetDrawFlag() const {
        return mDrawFlag;
    }
    void SetDrawFlag(u32 flag) {
        mDrawFlag = flag;
    }

    void SetTagProcessor(TagProcessorBase<T>* pProcessor);
    TagProcessorBase<T>* GetTagProcessor() const;
    void ResetTagProcessor() {
        mTagProcessor = &mDefaultTagProcessor;
    }

    f32 CalcLineWidth(const T* pStr, int len);
    f32 CalcStringWidth(const T* pStr, int len) const;
    void CalcStringRect(Rect* pRect, const T* pStr, int len) const;

    static int StrLen(const T* pStr);
    int VSNPrintf(T* buffer, u32 count, const T* pStr, std::va_list args);
    f32 VPrintf(const T* pStr, std::va_list args);
    f32 Printf(const T* pStr, ...);
    f32 Print(const T* pStr, int len);
    f32 Print(const T* pStr);
#else
    f32 GetWidthLimit() const {
        return mWidthLimit;
    }
    void SetWidthLimit(f32 limit) {
        mWidthLimit = limit;
    }
    void ResetWidthLimit() {
        mWidthLimit = NW4R_MATH_FLT_MAX;
    }

    f32 GetCharSpace() const {
        return mCharSpace;
    }
    void SetCharSpace(f32 space) {
        mCharSpace = space;
    }

    f32 GetLineSpace() const {
        return mLineSpace;
    }
    void SetLineSpace(f32 space) {
        mLineSpace = space;
    }

    int GetTabWidth() const {
        return mTabWidth;
    }
    void SetTabWidth(int width) {
        mTabWidth = width;
    }

    u32 GetDrawFlag() const {
        return mDrawFlag;
    }
    void SetDrawFlag(u32 flag) {
        mDrawFlag = flag;
    }

    TagProcessorBase<T>* GetTagProcessor() const {
        return mTagProcessor;
    }
    void SetTagProcessor(TagProcessorBase<T>* pProcessor) {
        mTagProcessor = pProcessor;
    }
    void ResetTagProcessor() {
        mTagProcessor = &mDefaultTagProcessor;
    }

    void SetLineHeight(f32 height);
    f32 GetLineHeight() const;

    f32 CalcFormatStringWidth(const T* pStr, ...) const;
    f32 CalcFormatStringHeight(const T* pStr, ...) const;
    void CalcFormatStringRect(Rect* pRect, const T* pStr, ...) const;
    void CalcVStringRect(Rect* pRect, const T* pStr, std::va_list args) const;

    f32 CalcStringWidth(const T* pStr, int len) const;
    f32 CalcStringHeight(const T* pStr, int len) const;
    void CalcStringRect(Rect* pRect, const T* pStr, int len) const;

    f32 Printf(const T* pStr, ...);
    f32 VPrintf(const T* pStr, std::va_list args);
    f32 Print(const T* pStr, int len);

    f32 PrintfMutable(const T* pStr, ...);
    f32 VPrintfMutable(const T* pStr, std::va_list args);
    f32 PrintMutable(const T* pStr, int len);

    static int VSNPrintf(T* buffer, u32 count, const T* pStr,
                         std::va_list args);

    f32 CalcLineWidth(const T* pStr, int len);
#endif

    static T* GetBuffer() {
        return mFormatBuffer;
    }
    static T* SetBuffer(T* pBuffer, u32 size) {
        T* pOldBuffer = mFormatBuffer;
        mFormatBuffer = pBuffer;
        mFormatBufferSize = size;
        return pOldBuffer;
    }

    static u32 GetBufferSize() {
        return mFormatBufferSize;
    }

private:
    static const int DEFAULT_FORMAT_BUFFER_SIZE = 256;

    static const u32 DRAWFLAG_MASK_ALL = DRAWFLAG_MASK_ALIGN_TEXT |
                                         DRAWFLAG_MASK_ALIGN_H |
                                         DRAWFLAG_MASK_ALIGN_V;

private:
#ifdef NW4HBM_MKW
    bool IsDrawFlagSet(u32 mask, u32 flag) const {
        return (mDrawFlag & mask) == flag;
    }

    int CalcLineRectImpl(Rect* pRect, const T* pStr, int len);
    void CalcStringRectImpl(Rect* pRect, const T* pStr, int len);

    f32 PrintImpl(const T* pStr, int len);
    f32 AdjustCursor(f32* pX, f32* pY, const T* pStr, int len);
#else
    bool CalcLineRectImpl(Rect* pRect, const T** ppStr, int len);
    void CalcStringRectImpl(Rect* pRect, const T* pStr, int len);

    f32 PrintImpl(const T* pStr, int len);
    f32 AdjustCursor(f32* pX, f32* pY, const T* pStr, int len);

    bool IsDrawFlagSet(u32 mask, u32 flag) const {
        return (mDrawFlag & mask) == flag;
    }
#endif

private:
#ifndef NW4HBM_MKW
    f32 mWidthLimit;                    // at 0x4C
#endif
    f32 mCharSpace;                     // at 0x4C (MKW) / 0x50
    f32 mLineSpace;                     // at 0x50 (MKW) / 0x54
    int mTabWidth;                      // at 0x54 (MKW) / 0x58
    u32 mDrawFlag;                      // at 0x58 (MKW) / 0x5C
    TagProcessorBase<T>* mTagProcessor; // at 0x5C (MKW) / 0x60

    static T* mFormatBuffer;
    static u32 mFormatBufferSize;
    static TagProcessorBase<T> mDefaultTagProcessor;
};

#ifdef NW4HBM_MKW
template <>
inline int TextWriterBase<char>::StrLen(const char* pStr) {
    return std::strlen(pStr);
}

template <>
inline int TextWriterBase<wchar_t>::StrLen(const wchar_t* pStr) {
    return std::wcslen(pStr);
}
#endif

#ifdef NW4HBM_MKW
template <>
inline int TextWriterBase<char>::VSNPrintf(char* pBuffer, u32 count,
                                           const char* pStr,
                                           std::va_list args) {

    return std::vsnprintf(pBuffer, count, pStr, args);
}

template <>
inline int TextWriterBase<wchar_t>::VSNPrintf(wchar_t* pBuffer, u32 count,
                                              const wchar_t* pStr,
                                              std::va_list args) {

    return std::vswprintf(pBuffer, count, pStr, args);
}
#endif

} // namespace ut
} // namespace nw4r

#endif
