#ifndef RVL_FACE_LIBRARY_ICON_H
#define RVL_FACE_LIBRARY_ICON_H

#include <RVLFaceLib/RFL_Types.h>
#include <RVLFaceLib/RFLi_Types.h>
#include <revolution/GX.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct RFLIconSetting {
    u16 width;
    u16 height;
    RFLIconBGType bgType;
    GXColor bgColor;
    BOOL drawXluOnly;
} RFLIconSetting;

RFLErrcode RFLMakeIcon(void* buf, RFLDataSource source, RFLMiddleDB* middleDB,
                       u16 index, RFLExpression expression,
                       const RFLIconSetting* setting);
void RFLiMakeIcon(void* buf, RFLiCharInfo* info, RFLExpression expression,
                  const RFLIconSetting* setting);
void RFLSetIconDrawDoneCallback(RFLCallback callback);

#ifdef __cplusplus
}
#endif

#endif
