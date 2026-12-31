#ifndef RFL_WIFI_H
#define RFL_WIFI_H

#include <RVLFaceLib/RVLFaceLibInternal.h>

#define RFLi_WIFI_PACKET_SIZE(max) ((max) * sizeof(RFLiStoreData) + 8)

typedef struct RFLiWiFiPacket {
    u32 validMask;         // at 0x0
    u16 num;               // at 0x4
    u16 unk6;              // at 0x6
    RFLiStoreData data[1]; // at 0x8
} RFLiWiFiPacket;

typedef struct RFLiWiFiInformation {
    u8 maxPerPlayer; // at 0x0
    u8 maxPlayers;   // at 0x1
    u16 myIndex;     // at 0x2
    u32 unk4;        // at 0x4
    u32 unk8;        // at 0x8
    u8* packets;     // at 0xC
} RFLiWiFiInformation;

static inline u32 getPacketIndex_(const RFLiWiFiInformation* info, u32 aid) {
    if (aid == info->myIndex) {
        aid = 0;
    } else if (aid >= info->myIndex) {
        aid = (u16)(aid - 1);
    }

    return aid;
}

RFLErrcode RFL_setReceivedPacketWithoutFlush(RFLiWiFiInformation* info,
                                             RFLiWiFiPacket* packet,
                                             u32 aid);

#endif
