#define NW4R_UT_COLOR_COPY_BY_CHANNEL
#include "nw4r/db/db_DbgPrintBase.h"

#include "rvl/GX.h"
#include "rvl/MTX.h"

#include <cstring>

namespace nw4r {
namespace db {

template <typename T> MEMiHeapHead* DbgPrintBase<T>::sHeap;
template <typename T> DbgPrintBase<T>* DbgPrintBase<T>::sInstance;

template <typename T> DbgPrintBase<T>* DbgPrintBase<T>::GetInstance() {
    return sInstance;
}

template <typename T> void DbgPrintBase<T>::Initialize(void* pBuffer, u32 size, ut::Color color) {
    SetBuffer(pBuffer, size);
    sInstance = new DbgPrintBase(color, NULL);
}

template <typename T>
void DbgPrintBase<T>::Initialize(void* pBuffer, u32 size, const ut::Font* pFont, ut::Color color) {
    SetBuffer(pBuffer, size);
    sInstance = new DbgPrintBase(color, pFont);
}

template <typename T> void DbgPrintBase<T>::SetFont(const ut::Font* pFont) {
    mFont = pFont;
}

template <typename T> const ut::Font* DbgPrintBase<T>::GetFont() const {
    return mFont;
}

template <typename T> void DbgPrintBase<T>::SetTextColor(ut::Color color) {
    mTextColor = color;
}

template <typename T> ut::Color DbgPrintBase<T>::GetTextColor() const {
    return mTextColor;
}

template <typename T> void DbgPrintBase<T>::SetFontSize(f32 size) {
    mFontSize = size;
}

template <typename T> f32 DbgPrintBase<T>::GetFontSize() const {
    return mFontSize;
}

template <typename T> void DbgPrintBase<T>::SetVisible(bool visible) {
    mIsVisible = visible;
}

template <typename T> bool DbgPrintBase<T>::IsVisible() const {
    return mIsVisible;
}

template <typename T> void DbgPrintBase<T>::Registerf(int x, int y, const T* pFmt, ...) {
    std::va_list args;
    va_start(args, pFmt);
    VRegisterf(x, y, 1, pFmt, args);
    va_end(args);
}

template <typename T> void DbgPrintBase<T>::Registerf(int x, int y, int frames, const T* pFmt, ...) {
    std::va_list args;
    va_start(args, pFmt);
    VRegisterf(x, y, frames, pFmt, args);
    va_end(args);
}

template <typename T>
void DbgPrintBase<T>::VRegisterf(int x, int y, int frames, const T* pFmt, std::va_list args) {
    // Strings of one frame are taken from one end of the heap and their format buffer from the other
    int align = frames == 1 ? -4 : 4;
    u32 size = (MEMGetAllocatableSizeForExpHeapEx(sHeap, 4) - sizeof(StringNode)) / 2;

    MEMSetGroupIDForExpHeap(sHeap, 0);
    T* pBuffer = static_cast<T*>(MEMAllocFromExpHeapEx(sHeap, size, align));

    if (pBuffer != NULL) {
        int len = ut::TextWriterBase<T>::VSNPrintf(pBuffer, size, pFmt, args);
        Register(x, y, frames, pBuffer, len);
        MEMFreeToExpHeap(sHeap, pBuffer);
    }
}

template <typename T> void DbgPrintBase<T>::Register(int x, int y, int frames, const T* pStr, int len) {
    u32 size = offsetof(StringNode, str) + len;
    int align = frames == 1 ? 4 : -4;

    MEMSetGroupIDForExpHeap(sHeap, 0);
    StringNode* pNode = static_cast<StringNode*>(MEMAllocFromExpHeapEx(sHeap, size, align));

    if (pNode != NULL) {
        pNode->x = x;
        pNode->y = y;
        pNode->frames = frames;
        pNode->len = len;
        std::memcpy(pNode->str, pStr, len);
        ut::List_Append(&mStringList, pNode);
    }
}

template <typename T> void DbgPrintBase<T>::Registf(int x, int y, const T* pFmt, ...) {
    std::va_list args;
    va_start(args, pFmt);
    VRegisterf(x, y, 1, pFmt, args);
    va_end(args);
}

template <typename T> void DbgPrintBase<T>::Registf(int x, int y, int frames, const T* pFmt, ...) {
    std::va_list args;
    va_start(args, pFmt);
    VRegisterf(x, y, frames, pFmt, args);
    va_end(args);
}

template <typename T> void DbgPrintBase<T>::VRegistf(int x, int y, int frames, const T* pFmt, std::va_list args) {
    VRegisterf(x, y, frames, pFmt, args);
}

template <typename T> void DbgPrintBase<T>::Regist(int x, int y, int frames, const T* pStr, int len) {
    Register(x, y, frames, pStr, len);
}

template <typename T> void DbgPrintBase<T>::Reset() {
    if (sHeap != NULL) {
        StringNode* pNode = GetNextNode();

        while (pNode != NULL) {
            StringNode* pNext = GetNextNode(pNode);
            Unregister(pNode);
            pNode = pNext;
        }
    }

    ut::List_Init(&mStringList, offsetof(StringNode, link));
}

template <typename T> void DbgPrintBase<T>::Flush() {
    ut::TextWriterBase<T> writer;

    if (mFont == NULL) {
        return;
    }

    writer.SetFont(*mFont);
    writer.SetTextColor(mTextColor);

    if (mFontSize >= 0.0f) {
        writer.SetFontSize(mFontSize);
    }

    writer.SetupGX();

    StringNode* pNode = GetNextNode();

    while (pNode != NULL) {
        StringNode* pNext = GetNextNode(pNode);

        if (mIsVisible) {
            writer.SetCursor(pNode->x, pNode->y);
            writer.Print(pNode->str, pNode->len);
        }

        if (--pNode->frames <= 0) {
            Unregister(pNode);
        }

        pNode = pNext;
    }
}

template <typename T> void DbgPrintBase<T>::Flush(int x, int y, int width, int height) {
    // Too small for a projection matrix, C_MTXOrtho writes past the end of it
    Mtx proj;
    Mtx view;

    f32 left = x;
    f32 top = y;
    f32 right = x + width;
    f32 bottom = y + height;

    C_MTXOrtho(reinterpret_cast<f32(*)[4]>(proj), top, bottom, left, right, 0.0f, 1.0f);
    GXSetProjection(reinterpret_cast<f32(*)[4]>(proj), GX_ORTHOGRAPHIC);

    PSMTXIdentity(view);
    GXLoadPosMtxImm(view, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);

    Flush();
}

template <typename T>
DbgPrintBase<T>::DbgPrintBase(ut::Color color, const ut::Font* pFont)
    : mFont(pFont), mTextColor(color), mFontSize(-1.0f), mIsVisible(true) {
    ut::List_Init(&mStringList, offsetof(StringNode, link));
}

template <typename T> DbgPrintBase<T>::~DbgPrintBase() {}

template <typename T> typename DbgPrintBase<T>::StringNode* DbgPrintBase<T>::GetNextNode() {
    return static_cast<StringNode*>(ut::List_GetFirst(&mStringList));
}

template <typename T> typename DbgPrintBase<T>::StringNode* DbgPrintBase<T>::GetNextNode(StringNode* pNode) {
    return static_cast<StringNode*>(ut::List_GetNext(&mStringList, pNode));
}

template <typename T> void DbgPrintBase<T>::Unregister(StringNode* pNode) {
    ut::List_Remove(&mStringList, pNode);
    MEMFreeToExpHeap(sHeap, pNode);
}

template <typename T> void DbgPrintBase<T>::SetBuffer(void* pBuffer, u32 size) {
    sHeap = MEMCreateExpHeapEx(pBuffer, size, 0);
}

template <typename T> void* DbgPrintBase<T>::ReleaseBuffer() {
    void* pBuffer = NULL;

    if (sHeap != NULL) {
        delete sInstance;

        pBuffer = sHeap;
        MEMDestroyExpHeap(sHeap);

        sHeap = NULL;
        sInstance = NULL;
    }

    return pBuffer;
}

template <typename T> void* DbgPrintBase<T>::operator new(size_t size) {
    MEMSetGroupIDForExpHeap(sHeap, 0);
    return MEMAllocFromExpHeapEx(sHeap, size, 4);
}

template <typename T> void DbgPrintBase<T>::operator delete(void* pBlock) {
    MEMFreeToExpHeap(sHeap, pBlock);
}

template class DbgPrintBase<char>;
template class DbgPrintBase<wchar_t>;

} // namespace db
} // namespace nw4r
