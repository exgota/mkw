#ifndef NW4R_DB_DBG_PRINT_BASE_H
#define NW4R_DB_DBG_PRINT_BASE_H

#include "common.h"

#include "nw4r/ut.h"
#include "rvl/MEM.h"

#include <cstdarg>

namespace nw4r {
namespace db {

/**
 * Queue of strings to draw on screen, each for a number of frames.
 *
 * The names of Reset, GetNextNode and Unregister describe what the functions do, their original names are unknown.
 */
template <typename T> class DbgPrintBase {
public:
    static DbgPrintBase* GetInstance();

    static void Initialize(void* pBuffer, u32 size, ut::Color color);
    static void Initialize(void* pBuffer, u32 size, const ut::Font* pFont, ut::Color color);

    void SetFont(const ut::Font* pFont);
    const ut::Font* GetFont() const;

    void SetTextColor(ut::Color color);
    ut::Color GetTextColor() const;

    void SetFontSize(f32 size);
    f32 GetFontSize() const;

    void SetVisible(bool visible);
    bool IsVisible() const;

    void Registerf(int x, int y, const T* pFmt, ...);
    void Registerf(int x, int y, int frames, const T* pFmt, ...);
    void VRegisterf(int x, int y, int frames, const T* pFmt, std::va_list args);
    void Register(int x, int y, int frames, const T* pStr, int len) DONT_INLINE;

    // Second set of names for the functions above
    void Registf(int x, int y, const T* pFmt, ...);
    void Registf(int x, int y, int frames, const T* pFmt, ...);
    void VRegistf(int x, int y, int frames, const T* pFmt, std::va_list args);
    void Regist(int x, int y, int frames, const T* pStr, int len);

    void Reset();

    void Flush();
    void Flush(int x, int y, int width, int height);

private:
    struct StringNode {
        int x;         // at 0x0
        int y;         // at 0x4
        int frames;    // at 0x8
        int len;       // at 0xC
        ut::Node link; // at 0x10
        T str[4 / sizeof(T)]; // at 0x18
    };

private:
    DbgPrintBase(ut::Color color, const ut::Font* pFont);
    ~DbgPrintBase();

    StringNode* GetNextNode();
    StringNode* GetNextNode(StringNode* pNode);
    void Unregister(StringNode* pNode);

    static void SetBuffer(void* pBuffer, u32 size);
    static void* ReleaseBuffer();

    static void* operator new(size_t size);
    static void operator delete(void* pBlock);

private:
    const ut::Font* mFont; // at 0x0
    ut::List mStringList;  // at 0x4
    ut::Color mTextColor;  // at 0x10
    f32 mFontSize;         // at 0x14, negative for the size of the font
    bool mIsVisible;       // at 0x18

    static MEMiHeapHead* sHeap;
    static DbgPrintBase* sInstance;
};

} // namespace db
} // namespace nw4r

#endif
