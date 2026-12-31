#include <RVLFaceLib/RVLFaceLibInternal.h>

#include <math.h>

RFLErrcode RFLMakeIcon(void* buf, RFLDataSource source, RFLMiddleDB* middleDB,
                       u16 index, RFLExpression expression,
                       const RFLIconSetting* setting) {
    RFLiCharInfo info;
    RFLErrcode err = RFLiPickupCharInfo(&info, source, middleDB, index);

    if (err == RFLErrcode_Success) {
        RFLiMakeIcon(buf, &info, expression, setting);
    }

    return err;
}

static const GXColor cLightColor = {255, 255, 255, 255};
static const GXColor cAmbColor = {160, 160, 160, 255};
static const RFLiCoordinateData cIconCoordinateData = {1, 2, 0,
                                                        FALSE, FALSE, FALSE};

static inline f32 RFLiAtan2f(f32 y, f32 x) {
    return atan2(y, x);
}

void RFLiMakeIcon(void* buf, RFLiCharInfo* info, RFLExpression expression,
                  const RFLIconSetting* setting) {
    RFLCharModel model;
    void* modelBuf;
    Mtx viewMtx;
    Mtx44 projMtx;
    GXLightObj light;
    f32 vp[GX_VIEWPORT_SZ];
    RFLDrawSetting drawSetting;
    RFLiCoordinateData coordData;
    u32 scissorX;
    u32 scissorY;
    u32 scissorWidth;
    u32 scissorHeight;
    GXColor backColor;
    RFLResolution resolution;
    u32 expFlag;
    f32 fovy;
    f32 aspect;

    coordData = coordinateData;
    coordinateData = cIconCoordinateData;

    if ((setting->width > 128 || setting->height > 128) &&
        RFLiGetUseDeluxTex()) {
        resolution = RFLResolution_256;
    } else if (setting->width > 64 || setting->height > 64) {
        resolution = RFLResolution_128;
    } else {
        resolution = RFLResolution_64;
    }

    expFlag = 1 << expression;
    modelBuf = RFLiAlloc32(RFLGetModelBufferSize(resolution, expFlag));
    RFLiInitCharModel(&model, info, modelBuf, resolution, expFlag);
    RFLSetExpression(&model, expression);

    if (setting->bgType == RFLIconBG_Direct) {
        backColor = setting->bgColor;
    } else {
        backColor = RFLGetFavoriteColor(info->personal.color);
    }
    backColor.a = 0;

    GXGetScissor(&scissorX, &scissorY, &scissorWidth, &scissorHeight);
    GXSetScissor(0, 0, setting->width, setting->height);
    RFLiSetupCopyTex(
        GX_TF_RGB5A3, setting->width, setting->height, buf, backColor);

    GXGetViewportv(vp);
    GXSetViewport(0.0f, 0.0f, setting->width, setting->height, 0.0f, 1.0f);

    { u32 height = setting->height; u32 width = setting->width; aspect = (f32)width / (f32)height; }
    if (setting->width < setting->height) {
        fovy = 2.0f * (57.29578f * RFLiAtan2f(43.2f / aspect, 500.0f));
    } else {
        fovy = 2.0f * (57.29578f * RFLiAtan2f(43.2f, 500.0f));
    }

    C_MTXPerspective(projMtx, fovy, aspect, 500.0f, 700.0f);
    GXSetProjection(projMtx, GX_PERSPECTIVE);

    {
        Vec cameraPos = {0.0f, 34.5f, 600.0f};
        Vec target = {0.0f, 34.5f, 0.0f};
        Vec cameraUp = {0.0f, 1.0f, 0.0f};
        C_MTXLookAt(viewMtx, &cameraPos, &cameraUp, &target);
    }

    GXInitLightColor(&light, cLightColor);
    {
        Vec pos = {1600.0f, 1500.0f, 6000.0f};
        PSMTXMultVec(viewMtx, &pos, &pos);
        GXInitLightPos(&light, pos.x, pos.y, pos.z);
        GXLoadLightObjImm(&light, GX_LIGHT0);
    }

    RFLSetMtx(&model, viewMtx);

    drawSetting.lightEnable = TRUE;
    drawSetting.lightMask = GX_LIGHT0;
    drawSetting.diffuse = GX_DF_CLAMP;
    drawSetting.attn = GX_AF_NONE;
    drawSetting.ambColor = cAmbColor;
    drawSetting.compLoc = FALSE;
    RFLLoadDrawSetting(&drawSetting);

    if (!setting->drawXluOnly) {
        GXSetColorUpdate(TRUE);
        GXSetAlphaUpdate(TRUE);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_COPY);
        RFLDrawOpa(&model);
    }

    GXSetZMode(TRUE, GX_LEQUAL, FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_COPY);
    GXSetColorUpdate(TRUE);
    GXSetAlphaUpdate(FALSE);
    RFLDrawXlu(&model);

    GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_INVSRCALPHA, GX_LO_COPY);
    GXSetAlphaUpdate(TRUE);
    GXSetColorUpdate(FALSE);
    RFLDrawXlu(&model);

    GXSetZMode(TRUE, GX_LEQUAL, TRUE);
    GXSetColorUpdate(TRUE);
    GXDrawDone();
    GXCopyTex(buf, TRUE);
    GXDrawDone();
    GXPixModeSync();

    RFLiFree(modelBuf);
    GXSetViewportv(vp);
    GXSetScissor(scissorX, scissorY, scissorWidth, scissorHeight);
    coordinateData = coordData;
}

