#include <RVLFaceLib/RFL_WiFi.h>

RFLErrcode fn_800C6010(const RFLiWiFiInformation* info);
RFLErrcode fn_800CC4A0(RFLiWiFiInformation* info, BOOL update);

#pragma dont_inline on
RFLErrcode fn_800CC480(RFLiWiFiInformation* info) {
    return fn_800CC4A0(info, TRUE);
}

RFLErrcode fn_800CC490(RFLiWiFiInformation* info) {
    return fn_800CC4A0(info, FALSE);
}
#pragma dont_inline reset

RFLErrcode fn_800CC4A0(RFLiWiFiInformation* info, BOOL update) {
    if (info == NULL) {
        return RFLErrcode_WrongParam;
    }

    if (!RFLAvailable()) {
        return RFLErrcode_NotAvailable;
    }

    if (RFLiIsWorking()) {
        return RFLErrcode_NotAvailable;
    }

    RFLiStartWorking();

    if (RFLiGetIsolation() || !update) {
        info->unk8 = info->unk4;
        RFLiEndWorking(RFLErrcode_Success);
    } else {
        info->unk8 = info->unk4;
        fn_800C6010(info);
    }

    return RFLGetAsyncStatus();
}
