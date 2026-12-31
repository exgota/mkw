#pragma legacy_struct_alignment on
// Adapted from the CC0 ss decompilation, src/nw4r/lyt/lyt_common.cpp.
#include "nw4r/lyt/lyt_common.h"

#include "nw4r/lyt/lyt_layout.h"
#include "nw4r/ut/ut_Color.h"

#include <string.h>

extern "C" {
void* MEMAllocFromAllocator(MEMAllocator* allocator, u32 size);
void MEMFreeToAllocator(MEMAllocator* allocator, void* block);
extern MEMAllocator* mspAllocator__Q34nw4r3lyt6Layout;
}

namespace nw4r {
namespace lyt {
namespace detail {

static inline void* AllocMemory(u32 size) {
    return MEMAllocFromAllocator(mspAllocator__Q34nw4r3lyt6Layout, size);
}

static inline void FreeMemory(void* block) {
    if (block != NULL) {
        MEMFreeToAllocator(mspAllocator__Q34nw4r3lyt6Layout, block);
    }
}

bool EqualsResName(const char* name1, const char* name2) {
    return strncmp(name1, name2, 16) == 0;
}

bool EqualsMaterialName(const char* name1, const char* name2) {
    return strncmp(name1, name2, 20) == 0;
}

bool TestFileHeader(const res::BinaryFileHeader& fileHeader, u32 testSig) {
    return testSig == GetSignatureInt(fileHeader.signature) && fileHeader.byteOrder == 0xFEFF;
}

TexCoordAry::TexCoordAry() : mCap(0), mNum(0), mpData(NULL) {}

void TexCoordAry::Free() {
    if (mpData != NULL) {
        FreeMemory(mpData);
        mpData = NULL;
        mCap = 0;
        mNum = 0;
    }
}

void TexCoordAry::Reserve(u8 num) {
    if (mCap < num) {
        Free();
        TexCoordData* const texCoords =
            static_cast<TexCoordData*>(AllocMemory(num * sizeof(TexCoordData)));
        mpData = texCoords != NULL ? texCoords : NULL;
        if (mpData != NULL) {
            mCap = num;
        }
    }
}

void TexCoordAry::SetSize(u8 num) {
    if (mpData != NULL && num <= mCap) {
        static TexCoordData texCoords = {
            math::VEC2(0.0f, 0.0f),
            math::VEC2(1.0f, 0.0f),
            math::VEC2(0.0f, 1.0f),
            math::VEC2(1.0f, 1.0f),
        };

        for (int j = mNum; j < num; j++) {
            for (int i = 0; i < TEXCOORD_VTX_COUNT; i++) {
                mpData[j][i] = texCoords[i];
            }
        }
        mNum = num;
    }
}

void TexCoordAry::Copy(const void* pResTexCoord, u8 texCoordNum) {
    mNum = mNum < texCoordNum ? texCoordNum : mNum;

    const TexCoordData* src = static_cast<const TexCoordData*>(pResTexCoord);
    for (int j = 0; j < texCoordNum; j++) {
        for (int i = 0; i < TEXCOORD_VTX_COUNT; i++) {
            mpData[j][i] = src[j][i];
        }
    }
}

bool IsModulateVertexColor(ut::Color* vtxColors, u8 glbAlpha) {
    if (glbAlpha != 0xFF) {
        return true;
    }

    if (vtxColors != NULL && (vtxColors[0] != 0xFFFFFFFF || vtxColors[1] != 0xFFFFFFFF ||
                              vtxColors[2] != 0xFFFFFFFF || vtxColors[3] != 0xFFFFFFFF)) {
        return true;
    }

    return false;
}

ut::Color MultipleAlpha(ut::Color col, u8 alpha) {
    ut::Color ret = col;
    if (alpha != 0xFF) {
        ret.a = (ret.a * alpha) / 0xFF;
    }
    return ret;
}

} // namespace detail
} // namespace lyt
} // namespace nw4r
