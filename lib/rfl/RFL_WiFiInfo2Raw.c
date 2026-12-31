#include <RVLFaceLib/RVLFaceLibInternal.h>

#include <string.h>

BOOL RFL_iCheckValidRaw(const void* data);

typedef struct RFLWiFiPacket {
    u32 mask; // at 0x0
    u16 max;  // at 0x4
    u16 unk6; // at 0x6
} RFLWiFiPacket;

typedef struct RFLWiFiInformation {
    u8 maxPerPacket; // at 0x0
    u8 unk1;         // at 0x1
    u16 selfIdx;     // at 0x2
    u32 unk4;        // at 0x4
    u32 unk8;        // at 0x8
    u8* packets;     // at 0xC
} RFLWiFiInformation;

RFLErrcode RFL_wiFiInfo2Raw(RFLiStoreData* dst, const RFLWiFiInformation* info,
                            u32 aid, u32 idx) {
    const RFLWiFiPacket* packet;

    if (dst == NULL) {
        return RFLErrcode_WrongParam;
    }

    if (info == NULL) {
        return RFLErrcode_WrongParam;
    }

    if (!RFLAvailable()) {
        return RFLErrcode_NotAvailable;
    }

    if (aid == info->selfIdx) {
        aid = 0;
    } else if (aid >= info->selfIdx) {
        aid = (u16)(aid - 1);
    }

    packet = (const RFLWiFiPacket*)(info->packets +
                                    (u16)aid * (info->maxPerPacket * sizeof(RFLiStoreData) + 8));

    if (RFL_iCheckValidRaw((const u8*)(packet + 1) + idx * sizeof(RFLiStoreData))) {
        memcpy(dst, &((const RFLiStoreData*)(packet + 1))[idx],
               sizeof(RFLiStoreData));
        return RFLErrcode_Success;
    }

    return RFLErrcode_Broken;
}
