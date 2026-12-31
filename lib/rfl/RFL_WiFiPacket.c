#include <RVLFaceLib/RFL_WiFi.h>

RFLiWiFiPacket* RFL_iGetWiFiPacket(const RFLiWiFiInformation* info, u32 aid) {
    aid = getPacketIndex_(info, aid);
    return (RFLiWiFiPacket*)(info->packets +
                             (u16)aid * RFLi_WIFI_PACKET_SIZE(info->maxPerPlayer));
}

RFLErrcode fn_800CC3F0(RFLiWiFiInformation* info, RFLiWiFiPacket* packet,
                       u32 aid) {
    if (info == NULL) {
        return RFLErrcode_WrongParam;
    }

    if (packet == NULL) {
        return RFLErrcode_WrongParam;
    }

    if (!RFLAvailable()) {
        return RFLErrcode_NotAvailable;
    }

    return RFL_setReceivedPacketWithoutFlush(info, packet, aid);
}
