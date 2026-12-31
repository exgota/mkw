#define NW4R_UT_COLOR_COPY_BY_CHANNEL
#include "nw4r/lyt/lyt_window.h"

#include "nw4r/lyt/lyt_common.h"
#include "nw4r/lyt/lyt_layout.h"
#include "nw4r/lyt/lyt_types.h"

namespace nw4r {
namespace lyt {
struct TextureFlipInfo {
    u8 coords[4][2]; // at 0x00
    u8 idx[2];       // at 0x8
};

namespace {
// look at TextureFlip enum in lyt_window.h
TextureFlipInfo &GetTextureFlipInfo(u8 textureFlip) {
    static TextureFlipInfo flipInfos[6] = {
  // TopL    TopR    BotL    BotR      idx
        {{{0, 0}, {1, 0}, {0, 1}, {1, 1}}, {0, 1}}, // Normal
        {{{1, 0}, {0, 0}, {1, 1}, {0, 1}}, {0, 1}}, // Horizontal Flip
        {{{0, 1}, {1, 1}, {0, 0}, {1, 0}}, {0, 1}}, // Vertical Flip
        {{{0, 1}, {0, 0}, {1, 1}, {1, 0}}, {1, 0}}, // Rotate 90
        {{{1, 1}, {0, 1}, {1, 0}, {0, 0}}, {0, 1}}, // Rotate 180
        {{{1, 0}, {1, 1}, {0, 0}, {0, 1}}, {1, 0}}, // Rotate 270
    };
    return flipInfos[textureFlip];
}

/**                                                        +----> +x
 *     LT                         RT                       |
 *      v                         v                        v
 *      +-------+-----------------+-------+  ^            -y
 *      |                ^        |       |  |
 *      |                t        |       |  |   VTX: (x, y)
 *      |                v        |       |  |     base = (x, y)
 *  LB->+-------+-----------------+       +  |     LT = (         x , y         )
 *      |       |                 |       |  |     RT = ( x + w - r , y         )
 *      |       |                 |       |  |     LB = (         x , y - t     )
 *      |<- l ->|                 |<- r ->|  h     RB = (     x + l , y - h + b )
 *      |       |                 |       |  |   SIZE: (w, h)
 *      |       | RB (at +)       |       |  |     LT = ( w - r , t     )
 *      |       | V               |       |  |     RT = (     r , h - b )
 *      +       +-----------------+-------+  |     LB = (     l , h - t )
 *      |       |        ^                |  |     RB = ( w - l , b     )
 *      |       |        b                |  |
 *      |       |        v                |  |
 *      +-------+-----------------+-------+  v
 *      <--------------- w --------------->
 */

void GetLTFrameSize(
    math::VEC2 *pPt, Size *pSize, const math::VEC2 &basePt, const Size &windSize, const WindowFrameSize &frameSize
) {
    *pPt = basePt;
    pSize->width = windSize.width - frameSize.r;
    pSize->height = frameSize.t;
}

void GetLTTexCoord(math::VEC2 *texCds, const Size &polSize, const Size &texSize, u8 textureFlip) {
    const TextureFlipInfo &flipInfo = GetTextureFlipInfo(textureFlip);

    int ix = flipInfo.idx[0];
    int iy = flipInfo.idx[1];
    math::VEC2 tSz(texSize.width, texSize.height);

    // clang-format off
    texCds[TopL][ix] = texCds[BotL][ix] = flipInfo.coords[TopL][ix];
    texCds[TopL][iy] = texCds[TopR][iy] = flipInfo.coords[TopL][iy];

    texCds[BotR][ix] = texCds[TopR][ix] = flipInfo.coords[TopL][ix] +  polSize.width / ((flipInfo.coords[TopR][ix] - flipInfo.coords[TopL][ix]) * tSz[ix]);
    texCds[BotR][iy] = texCds[BotL][iy] = flipInfo.coords[TopL][iy] + polSize.height / ((flipInfo.coords[BotL][iy] - flipInfo.coords[TopL][iy]) * tSz[iy]);
    // clang-format on
}

void GetRTFrameSize(
    math::VEC2 *pPt, Size *pSize, const math::VEC2 &basePt, const Size &windSize, const WindowFrameSize &frameSize
) {
    *pPt = math::VEC2(basePt.x + windSize.width - frameSize.r, basePt.y);
    pSize->width = frameSize.r;
    pSize->height = windSize.height - frameSize.b;
}

void GetRTTexCoord(math::VEC2 *texCds, const Size &polSize, const Size &texSize, u8 textureFlip) {
    const TextureFlipInfo &flipInfo = GetTextureFlipInfo(textureFlip);
    int ix = flipInfo.idx[0];
    int iy = flipInfo.idx[1];

    math::VEC2 tSz(texSize.width, texSize.height);
    // clang-format off
    texCds[TopR][ix] = texCds[BotR][ix] = flipInfo.coords[TopR][ix];
    texCds[TopR][iy] = texCds[TopL][iy] = flipInfo.coords[TopR][iy];

    texCds[BotL][ix] = texCds[TopL][ix] = flipInfo.coords[TopR][ix] +  polSize.width / ((flipInfo.coords[TopL][ix] - flipInfo.coords[TopR][ix]) * tSz[ix]);
    texCds[BotL][iy] = texCds[BotR][iy] = flipInfo.coords[TopR][iy] + polSize.height / ((flipInfo.coords[BotR][iy] - flipInfo.coords[TopR][iy]) * tSz[iy]);
    // clang-format on
}

void GetLBFrameSize(
    math::VEC2 *pPt, Size *pSize, const math::VEC2 &basePt, const Size &windSize, const WindowFrameSize &frameSize
) {
    *pPt = math::VEC2(basePt.x, basePt.y - frameSize.t);

    pSize->width = frameSize.l;
    pSize->height = windSize.height - frameSize.t;
}

void GetLBTexCoord(math::VEC2 *texCds, const Size &polSize, const Size &texSize, u8 textureFlip) {
    const TextureFlipInfo &flipInfo = GetTextureFlipInfo(textureFlip);
    int ix = flipInfo.idx[0];
    int iy = flipInfo.idx[1];

    math::VEC2 tSz(texSize.width, texSize.height);
    // clang-format off
    texCds[BotL][ix] = texCds[TopL][ix] = flipInfo.coords[BotL][ix];
    texCds[BotL][iy] = texCds[BotR][iy] = flipInfo.coords[BotL][iy];

    texCds[TopR][ix] = texCds[BotR][ix] = flipInfo.coords[BotL][ix] +  polSize.width /  ((flipInfo.coords[BotR][ix] - flipInfo.coords[BotL][ix]) * tSz[ix]);
    texCds[TopR][iy] = texCds[TopL][iy] = flipInfo.coords[BotL][iy] + polSize.height /  ((flipInfo.coords[TopL][iy] - flipInfo.coords[BotL][iy]) * tSz[iy]);

    // clang-format on
}

void GetRBFrameSize(
    math::VEC2 *pPt, Size *pSize, const math::VEC2 &basePt, const Size &windSize, const WindowFrameSize &frameSize
) {
    *pPt = math::VEC2(basePt.x + frameSize.l, basePt.y - windSize.height + frameSize.b);
    pSize->width = windSize.width - frameSize.l;
    pSize->height = frameSize.b;
}

void GetRBTexCoord(math::VEC2 *texCds, const Size &polSize, const Size &texSize, u8 textureFlip) {
    const TextureFlipInfo &flipInfo = GetTextureFlipInfo(textureFlip);
    int ix = flipInfo.idx[0];
    int iy = flipInfo.idx[1];
    math::VEC2 tSz(texSize.width, texSize.height);

    // clang-format off
    texCds[BotR][ix] = texCds[TopR][ix] = flipInfo.coords[BotR][ix];
    texCds[BotR][iy] = texCds[BotL][iy] = flipInfo.coords[BotR][iy];

    texCds[TopL][ix] = texCds[BotL][ix] = flipInfo.coords[BotR][ix] +  polSize.width / ((flipInfo.coords[BotL][ix] - flipInfo.coords[BotR][ix]) * tSz[ix]);
    texCds[TopL][iy] = texCds[TopR][iy] = flipInfo.coords[BotR][iy] + polSize.height / ((flipInfo.coords[TopR][iy] - flipInfo.coords[BotR][iy]) * tSz[iy]);
    // clang-format on
}
} // namespace

NW4R_UT_RTTI_DEF_DERIVED(Window, Pane);

Window::Window(const res::Window *pBlock, const ResBlockSet &resBlockSet) : Pane(pBlock), mContent() {
    const res::WindowContent *pResContent =
        detail::ConvertOffsToPtr<const res::WindowContent>(pBlock, pBlock->contentOffset);

    u8 texCoordNum = ut::Min<u8>(pResContent->texCoordNum, 8);

    InitContent(texCoordNum);

    const u32 *const matOffsTbl = detail::ConvertOffsToPtr<u32>(resBlockSet.pMaterialList, sizeof(res::MaterialList));

    mContentInflation = pBlock->inflation;
    for (int i = 0; i < TEXCOORD_VTX_COUNT; i++) {
        mContent.vtxColors[i] = pResContent->vtxCols[i];
    }

    if (texCoordNum && !mContent.texCoordAry.IsEmpty()) {
        mContent.texCoordAry.Copy(&pResContent[1], texCoordNum);
    }

    const res::Material *pResMaterial =
        detail::ConvertOffsToPtr<res::Material>(resBlockSet.pMaterialList, matOffsTbl[pResContent->materialIdx]);
    mpMaterial = Layout::NewObj<Material>(pResMaterial, resBlockSet);

    mFrameNum = 0;
    mFrames = nullptr;
    if (pBlock->frameNum) {
        InitFrame(pBlock->frameNum);
        const u32 *frameOffsetTable = detail::ConvertOffsToPtr<u32>(pBlock, pBlock->frameOffsetTableOffset);
        for (int i = 0; i < mFrameNum; i++) {
            const res::WindowFrame *pResWindowFrame =
                detail::ConvertOffsToPtr<res::WindowFrame>(pBlock, frameOffsetTable[i]);
            mFrames[i].textureFlip = pResWindowFrame->textureFlip;
            const res::Material *const pResMaterial = detail::ConvertOffsToPtr<res::Material>(
                resBlockSet.pMaterialList, matOffsTbl[pResWindowFrame->materialIdx]
            );
            mFrames[i].pMaterial = Layout::NewObj<Material>(pResMaterial, resBlockSet);
        }
    }
}

void Window::InitContent(u8 texNum) {
    if (texNum) {
        ReserveTexCoord(texNum);
    }
}

void Window::InitFrame(u8 frameNum) {
    mFrameNum = 0;
    mFrames = Layout::NewArray<Frame>(frameNum);
    if (mFrames) {
        mFrameNum = frameNum;
    }
}

Window::~Window() {
    Layout::DeleteArray(mFrames, mFrameNum);
    if (mpMaterial && !mpMaterial->IsUserAllocated()) {
        Layout::DeleteObj(mpMaterial);
        mpMaterial = nullptr;
    }
    mContent.texCoordAry.Free();
}

void Window::ReserveTexCoord(u8 num) {
    mContent.texCoordAry.Reserve(num);
}

Material *Window::FindMaterialByName(const char *findName, bool bRecursive) {
    if (mpMaterial && detail::EqualsMaterialName(mpMaterial->GetName(), findName)) {
        return mpMaterial;
    }

    for (int i = 0; i < mFrameNum; i++) {
        if (detail::EqualsMaterialName(mFrames[i].pMaterial->GetName(), findName)) {
            return mFrames[i].pMaterial;
        }
    }

    if (bRecursive) {
        for (ut::LinkList<Pane, 4>::Iterator it = mChildList.GetBeginIter(); it != mChildList.GetEndIter(); it++) {
            Material *pMat = it->FindMaterialByName(findName, bRecursive);
            if (pMat) {
                return pMat;
            }
        }
    }
    return nullptr;
}

ut::Color Window::GetVtxColor(u32 idx) const {
    return mContent.vtxColors[idx];
}

void Window::SetVtxColor(u32 idx, ut::Color value) {
    mContent.vtxColors[idx] = value;
}

u8 Window::GetVtxColorElement(u32 idx) const {
    return detail::GetVtxColorElement(mContent.vtxColors, idx);
}

void Window::SetVtxColorElement(u32 idx, u8 value) {
    detail::SetVtxColElement(mContent.vtxColors, idx, value);
}

void Window::DrawSelf(const DrawInfo &drawInfo) {
    LoadMtx(drawInfo);
    WindowFrameSize frameSize = GetFrameSize(mFrameNum, mFrames);
    math::VEC2 basePt = GetVtxPos();
    DrawContent(basePt, frameSize, mGlbAlpha);
    switch (mFrameNum) {
        case 1: DrawFrame(basePt, mFrames[0], frameSize, mGlbAlpha); break;
        case 4: DrawFrame4(basePt, mFrames, frameSize, mGlbAlpha); break;
        case 8: DrawFrame8(basePt, mFrames, frameSize, mGlbAlpha); break;
    }
}

void Window::AnimateSelf(u32 option) {
    Pane::AnimateSelf(option);
    if (IsVisible() || !(option & 1)) {
        for (int i = 0; i < mFrameNum; i++) {
            mFrames[i].pMaterial->Animate();
        }
    }
}

void Window::UnbindAnimationSelf(AnimTransform *pAnimTrans) {
    for (int i = 0; i < mFrameNum; i++) {
        mFrames[i].pMaterial->UnbindAnimation(pAnimTrans);
    }
    Pane::UnbindAnimationSelf(pAnimTrans);
}

void Window::DrawContent(const math::VEC2 &basePt, const WindowFrameSize &frameSize, u8 alpha) {
    bool bUseVtxCol = detail::IsModulateVertexColor(mContent.vtxColors, alpha);
    bUseVtxCol = mpMaterial->SetupGX(bUseVtxCol, alpha);
    detail::SetVertexFormat(bUseVtxCol, mContent.texCoordAry.GetSize());

    detail::DrawQuad(
        math::VEC2(basePt.x + frameSize.l - mContentInflation.l, basePt.y - frameSize.t + mContentInflation.t),
        Size(
            mSize.width - frameSize.l + mContentInflation.l - frameSize.r + mContentInflation.r,
            mSize.height - frameSize.t + mContentInflation.t - frameSize.b + mContentInflation.b
        ),
        mContent.texCoordAry.GetSize(), mContent.texCoordAry.GetArray(), bUseVtxCol ? mContent.vtxColors : nullptr,
        alpha
    );
}

void Window::DrawFrame(const math::VEC2 &basePt, const Frame &frame, const WindowFrameSize &frameSize, u8 alpha) {
    if (frame.pMaterial->GetTextureNum() != 0) {
        bool bUseVtxCol = detail::IsModulateVertexColor(nullptr, alpha);
        bUseVtxCol = frame.pMaterial->SetupGX(bUseVtxCol, alpha);

        detail::SetVertexFormat(bUseVtxCol, 1);
        Size texSize = detail::GetTextureSize(frame.pMaterial, 0);

        ut::Color vtxColors[4];
        detail::TexCoordData texCds[1];
        math::VEC2 polPt;
        Size polSize;

        // Splits Frame into 4 Corners (repeats frame for each part (texture is quartered))
        // Not sure if just edges or Quadrants
        // (Top Left Quadrant)
        GetLTFrameSize(&polPt, &polSize, basePt, mSize, frameSize);
        {
            // GetLTTexCoord() written out: the first quad only matches with its corner values held in locals.
            const TextureFlipInfo &info = GetTextureFlipInfo(TEXFLIP_NONE);
            u8 ix = info.idx[0];
            u8 iy = info.idx[1];
            u8 x = info.coords[TopL][ix];
            u8 y = info.coords[TopL][iy];
            f32 height = texSize.height;
            f32 width = texSize.width;
            math::VEC2 tSz(width, height);
            texCds[0][TopL][ix] = texCds[0][BotL][ix] = x;
            texCds[0][TopL][iy] = texCds[0][TopR][iy] = y;
            texCds[0][BotR][ix] = texCds[0][TopR][ix] = x + polSize.width / ((info.coords[TopR][ix] - x) * tSz[ix]);
            texCds[0][BotR][iy] = texCds[0][BotL][iy] = y + polSize.height / ((info.coords[BotL][iy] - y) * tSz[iy]);
        }
        detail::DrawQuad(polPt, polSize, 1, texCds, bUseVtxCol ? vtxColors : nullptr, alpha);

        // (Top Right Quadrant)
        GetRTFrameSize(&polPt, &polSize, basePt, mSize, frameSize);
        GetRTTexCoord(texCds[0], polSize, texSize, TEXFLIP_HORIZONTAL);
        detail::DrawQuad(polPt, polSize, 1, texCds, bUseVtxCol ? vtxColors : nullptr, alpha);

        // (Bottom Right Quadrant)
        GetRBFrameSize(&polPt, &polSize, basePt, mSize, frameSize);
        GetRBTexCoord(texCds[0], polSize, texSize, TEXFLIP_ROTATE_180);
        detail::DrawQuad(polPt, polSize, 1, texCds, bUseVtxCol ? vtxColors : nullptr, alpha);

        // (Bottom Left Quadrant)
        GetLBFrameSize(&polPt, &polSize, basePt, mSize, frameSize);
        GetLBTexCoord(texCds[0], polSize, texSize, TEXFLIP_VERTICAL);
        detail::DrawQuad(polPt, polSize, 1, texCds, bUseVtxCol ? vtxColors : nullptr, alpha);
    }
}

void Window::DrawFrame4(const math::VEC2 &basePt, const Frame *frame, const WindowFrameSize &frameSize, u8 alpha) {
    ut::Color vtxColors[4];
    detail::TexCoordData texCds[1];
    math::VEC2 polPt;
    Size polSize;

    bool bModVtxCol = detail::IsModulateVertexColor(nullptr, alpha);
    if (frame[0].pMaterial->GetTextureNum() != 0) {
        bool bUseVtxCol = frame[0].pMaterial->SetupGX(bModVtxCol, alpha);
        GetLTFrameSize(&polPt, &polSize, basePt, mSize, frameSize);
        GetLTTexCoord(texCds[0], polSize, detail::GetTextureSize(frame[0].pMaterial, 0), frame[0].textureFlip);
        detail::SetVertexFormat(bUseVtxCol, 1);
        detail::DrawQuad(polPt, polSize, 1, texCds, bUseVtxCol ? vtxColors : nullptr, alpha);
    }

    if (frame[1].pMaterial->GetTextureNum() != 0) {
        bool bUseVtxCol = frame[1].pMaterial->SetupGX(bModVtxCol, alpha);
        GetRTFrameSize(&polPt, &polSize, basePt, mSize, frameSize);
        GetRTTexCoord(texCds[0], polSize, detail::GetTextureSize(frame[1].pMaterial, 0), frame[1].textureFlip);
        detail::SetVertexFormat(bUseVtxCol, 1);
        detail::DrawQuad(polPt, polSize, 1, texCds, bUseVtxCol ? vtxColors : nullptr, alpha);
    }

    if (frame[3].pMaterial->GetTextureNum() != 0) {
        bool bUseVtxCol = frame[3].pMaterial->SetupGX(bModVtxCol, alpha);
        GetRBFrameSize(&polPt, &polSize, basePt, mSize, frameSize);
        GetRBTexCoord(texCds[0], polSize, detail::GetTextureSize(frame[3].pMaterial, 0), frame[3].textureFlip);
        detail::SetVertexFormat(bUseVtxCol, 1);
        detail::DrawQuad(polPt, polSize, 1, texCds, bUseVtxCol ? vtxColors : nullptr, alpha);
    }

    if (frame[2].pMaterial->GetTextureNum() != 0) {
        bool bUseVtxCol = frame[2].pMaterial->SetupGX(bModVtxCol, alpha);
        GetLBFrameSize(&polPt, &polSize, basePt, mSize, frameSize);
        GetLBTexCoord(texCds[0], polSize, detail::GetTextureSize(frame[2].pMaterial, 0), frame[2].textureFlip);
        detail::SetVertexFormat(bUseVtxCol, 1);
        detail::DrawQuad(polPt, polSize, 1, texCds, bUseVtxCol ? vtxColors : nullptr, alpha);
    }
}

/**                                                        +----> +x
 *     LT       T                 RT                       |
 *      v       v                 v                        v
 *      +-------+-----------------+-------+  ^            -y
 *      |       |        ^        |       |  |   VTX: (x, y)
 *      |       |        t        |       |  |     base = (x, y)
 *      |       |        v        |       |  |     LT = (         x , y         ) | L = (         x , y - t     )
 *   L->+-------+-----------------+-------+  |     RT = ( x + w - r , y         ) | R = ( x + w - r , y - t     )
 *      |       |                ^|       |  |     LB = ( y - h + b , y - h + b ) | T = (     x + l , y         )
 *      |       |                R|       |  |     RB = ( x + w - r , y - h + b ) | B = (     x + l , y - h + b )
 *      |<- l ->|                 |<- r ->|  h
 *      |       |                 |       |  |   SIZE: (w, h)
 *      |       |B              RB|       |  |     LT = ( l , t ) | L = (         l , h - t - b )
 *      |       |V               V|       |  |     RT = ( r , t ) | R = (         r , h - t - b )
 *  LB->+-------+-----------------+-------+  |     LB = ( l , b ) | T = ( w - l - r , t         )
 *      |       |        ^        |       |  |     RB = ( r , b ) | B = ( w - l - r , b         )
 *      |       |        b        |       |  |
 *      |       |        v        |       |  |
 *      +-------+-----------------+-------+  v
 *      <--------------- w --------------->
 */

void Window::DrawFrame8(const math::VEC2 &basePt, const Frame *frame, const WindowFrameSize &frameSize, u8 alpha) {
    ut::Color vtxColors[4];
    detail::TexCoordData texCds[1];
    Size polSize;

    bool bModVtxCol = detail::IsModulateVertexColor(nullptr, alpha);
    // TOP LEFT
    if (frame[0].pMaterial->GetTextureNum() != 0) {
        bool bUseVtxCol = frame[0].pMaterial->SetupGX(bModVtxCol, alpha);
        polSize = Size(frameSize.l, frameSize.t);
        GetLTTexCoord(texCds[0], polSize, detail::GetTextureSize(frame[0].pMaterial, 0), frame[0].textureFlip);
        detail::SetVertexFormat(bUseVtxCol, 1);
        detail::DrawQuad(basePt, polSize, 1, texCds, bUseVtxCol ? vtxColors : nullptr, alpha);
    }
    // TOP
    if (frame[6].pMaterial->GetTextureNum() != 0) {
        bool bUseVtxCol = frame[6].pMaterial->SetupGX(bModVtxCol, alpha);
        polSize = Size(mSize.width - frameSize.l - frameSize.r, frameSize.t);
        GetLTTexCoord(texCds[0], polSize, detail::GetTextureSize(frame[6].pMaterial, 0), frame[6].textureFlip);
        detail::SetVertexFormat(bUseVtxCol, 1);
        detail::DrawQuad(
            math::VEC2(basePt.x + frameSize.l, basePt.y), polSize, 1, texCds, bUseVtxCol ? vtxColors : nullptr, alpha
        );
    }
    // TOP RIGHT
    if (frame[1].pMaterial->GetTextureNum() != 0) {
        bool bUseVtxCol = frame[1].pMaterial->SetupGX(bModVtxCol, alpha);
        polSize = Size(frameSize.r, frameSize.t);
        GetRTTexCoord(texCds[0], polSize, detail::GetTextureSize(frame[1].pMaterial, 0), frame[1].textureFlip);
        detail::SetVertexFormat(bUseVtxCol, 1);
        detail::DrawQuad(
            math::VEC2(basePt.x + mSize.width - frameSize.r, basePt.y), polSize, 1, texCds,
            bUseVtxCol ? vtxColors : nullptr, alpha
        );
    }
    // RIGHT
    if (frame[5].pMaterial->GetTextureNum() != 0) {
        bool bUseVtxCol = frame[5].pMaterial->SetupGX(bModVtxCol, alpha);
        polSize = Size(frameSize.r, mSize.height - frameSize.t - frameSize.b);
        GetRTTexCoord(texCds[0], polSize, detail::GetTextureSize(frame[5].pMaterial, 0), frame[5].textureFlip);
        detail::SetVertexFormat(bUseVtxCol, 1);
        detail::DrawQuad(
            math::VEC2(basePt.x + mSize.width - frameSize.r, basePt.y - frameSize.t), polSize, 1, texCds,
            bUseVtxCol ? vtxColors : nullptr, alpha
        );
    }
    // BOTTOM RIGHT
    if (frame[3].pMaterial->GetTextureNum() != 0) {
        bool bUseVtxCol = frame[3].pMaterial->SetupGX(bModVtxCol, alpha);
        polSize = Size(frameSize.r, frameSize.b);
        GetRBTexCoord(texCds[0], polSize, detail::GetTextureSize(frame[3].pMaterial, 0), frame[3].textureFlip);
        detail::SetVertexFormat(bUseVtxCol, 1);
        detail::DrawQuad(
            math::VEC2(basePt.x + mSize.width - frameSize.r, basePt.y - mSize.height + frameSize.b), polSize, 1, texCds,
            bUseVtxCol ? vtxColors : nullptr, alpha
        );
    }
    // BOTTOM
    if (frame[7].pMaterial->GetTextureNum() != 0) {
        bool bUseVtxCol = frame[7].pMaterial->SetupGX(bModVtxCol, alpha);
        polSize = Size(mSize.width - frameSize.l - frameSize.r, frameSize.b);
        GetRBTexCoord(texCds[0], polSize, detail::GetTextureSize(frame[7].pMaterial, 0), frame[7].textureFlip);
        detail::SetVertexFormat(bUseVtxCol, 1);
        detail::DrawQuad(
            math::VEC2(basePt.x + frameSize.l, basePt.y - mSize.height + frameSize.b), polSize, 1, texCds,
            bUseVtxCol ? vtxColors : nullptr, alpha
        );
    }
    // BOTTOM LEFT
    if (frame[2].pMaterial->GetTextureNum() != 0) {
        bool bUseVtxCol = frame[2].pMaterial->SetupGX(bModVtxCol, alpha);
        polSize = Size(frameSize.l, frameSize.b);
        GetLBTexCoord(texCds[0], polSize, detail::GetTextureSize(frame[2].pMaterial, 0), frame[2].textureFlip);
        detail::SetVertexFormat(bUseVtxCol, 1);
        detail::DrawQuad(
            math::VEC2(basePt.x, basePt.y - mSize.height + frameSize.b), polSize, 1, texCds,
            bUseVtxCol ? vtxColors : nullptr, alpha
        );
    }
    // LEFT
    if (frame[4].pMaterial->GetTextureNum() != 0) {
        bool bUseVtxCol = frame[4].pMaterial->SetupGX(bModVtxCol, alpha);
        polSize = Size(frameSize.l, mSize.height - frameSize.t - frameSize.b);
        GetLBTexCoord(texCds[0], polSize, detail::GetTextureSize(frame[4].pMaterial, 0), frame[4].textureFlip);
        detail::SetVertexFormat(bUseVtxCol, 1);
        detail::DrawQuad(
            math::VEC2(basePt.x, basePt.y - frameSize.t), polSize, 1, texCds, bUseVtxCol ? vtxColors : nullptr, alpha
        );
    }
}

WindowFrameSize Window::GetFrameSize(u8 frameNum, const Frame *frames) {
    WindowFrameSize ret = {0.0f, 0.0f, 0.0f, 0.0f};
    switch (frameNum) {
        case 1: {
            Size texSize = detail::GetTextureSize(frames[0].pMaterial, 0);
            ret.l = texSize.width;
            ret.t = texSize.height;
            ret.r = texSize.width;
            ret.b = texSize.height;
        } break;
        case 4:
        case 8: {
            Size texSize = detail::GetTextureSize(frames[0].pMaterial, 0);
            ret.l = texSize.width;
            ret.t = texSize.height;
            texSize = detail::GetTextureSize(frames[3].pMaterial, 0);
            ret.r = texSize.width;
            ret.b = texSize.height;
        } break;
    }
    return ret;
}

u8 Window::GetMaterialNum() const {
    return mFrameNum + 1;
}

Material *Window::GetMaterial(u32 idx) const {
    if (idx == 0) {
        return GetContentMaterial();
    } else {
        return GetFrameMaterial(idx - 1);
    }
}

Material *Window::GetFrameMaterial(u32 frameIdx) const {
    if (frameIdx >= mFrameNum) {
        return nullptr;
    }
    return mFrames[frameIdx].pMaterial;
}

Material *Window::GetContentMaterial() const {
    return reinterpret_cast<const Pane *>(this)->GetMaterial();
}

} // namespace lyt

} // namespace nw4r
