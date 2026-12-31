#include <RVLFaceLib/RFL_WiFi.h>

#include <string.h>

u32 RFL_getWifiInfoBufferSize(u32 maxPerPlayer, u32 maxPlayers) {
    u32 packetSize = RFLi_WIFI_PACKET_SIZE(maxPerPlayer);
    return packetSize * (maxPlayers - 1);
}

RFLErrcode RFL_initWiFiInformation(RFLiWiFiInformation* info, void* buf,
                                   u32 myIndex, u8 maxPlayers,
                                   u8 maxPerPlayer) {
    if (info == NULL) {
        return RFLErrcode_WrongParam;
    }

    if (buf == NULL) {
        return RFLErrcode_WrongParam;
    }

    if (myIndex >= maxPlayers) {
        return RFLErrcode_WrongParam;
    }

    if (maxPlayers >= 32) {
        return RFLErrcode_WrongParam;
    }

    if ((maxPlayers - 1) * maxPerPlayer >= 100) {
        return RFLErrcode_WrongParam;
    }

    memset(info, 0, sizeof(RFLiWiFiInformation));
    info->maxPerPlayer = maxPerPlayer;
    info->maxPlayers = maxPlayers;
    info->myIndex = myIndex;
    info->unk8 = 0;
    info->unk4 = 0;
    info->packets = buf;

    return RFLErrcode_Success;
}
