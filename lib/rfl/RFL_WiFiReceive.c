#include <RVLFaceLib/RFL_WiFi.h>

#include <string.h>

BOOL RFL_iCheckValidRaw(const void* data);

RFLErrcode RFL_setReceivedPacketWithoutFlush(RFLiWiFiInformation* info,
                                             RFLiWiFiPacket* packet,
                                             u32 aid) {
    u32 index;
    u32 size;
    RFLErrcode err;
    u16 i;

    err = RFLErrcode_Success;
    if (info->myIndex == aid) {
        return RFLErrcode_WrongParam;
    }

    index = getPacketIndex_(info, aid);
    if ((u16)index >= info->maxPlayers - 1) {
        return RFLErrcode_WrongParam;
    }

    info->unk8 &= ~(1 << aid);
    size = RFLi_WIFI_PACKET_SIZE(packet->num);

    for (i = 0; i < packet->num; i++) {
        if (packet->validMask & (1 << i)) {
            if (!RFL_iCheckValidRaw(&packet->data[i])) {
                err = RFLErrcode_Broken;
            }
        }
    }

    memcpy(info->packets + (u16)index * RFLi_WIFI_PACKET_SIZE(info->maxPerPlayer),
           packet, size);

    return err;
}
