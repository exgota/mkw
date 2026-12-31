#include <RVLFaceLib/RVLFaceLibInternal.h>

typedef struct RFLiWiFiPacket {
    u8 unk0[4];
    u16 count;
    u16 unk6;
    RFLiStoreData raw[1];
} RFLiWiFiPacket;

typedef struct RFLiWiFiInfo {
    u8 maxNum;
    u8 unk1;
    u16 myIdx;
    u32 unk4;
    u32 mask;
    u8* data;
} RFLiWiFiInfo;

BOOL RFL_iCheckValidRaw(const RFLiCharData* raw);

RFLErrcode RFL_wiFiInfo2MiddleDB(RFLMiddleDB* db, const RFLiWiFiInfo* info, u32 idx) {
    RFLiMiddleDB* idb = (RFLiMiddleDB*)db;
    RFLiWiFiPacket* packet;
    RFLiStoreData* raw;
    int i;

    if (idb == NULL) {
        return RFLErrcode_WrongParam;
    }
    if (info == NULL) {
        return RFLErrcode_WrongParam;
    }
    if (!RFLAvailable()) {
        return RFLErrcode_NotAvailable;
    }

    if (info->mask & !(1 << idx)) {
        return RFLErrcode_DBNodata;
    }

    if (idx == info->myIdx) {
        idx = 0;
    } else if (idx >= info->myIdx) {
        idx = (u16)(idx - 1);
    }

    packet = (RFLiWiFiPacket*)(info->data + (u16)idx * (info->maxNum * sizeof(RFLiStoreData) + 8));

    if (idb->size == 0) {
        return RFLErrcode_WrongParam;
    }
    if (idb->type != 5) {
        return RFLErrcode_WrongParam;
    }

    idb->storedSize = 0;
    memset(idb->data, 0, idb->size * sizeof(RFLiHiddenCharData));

    for (i = 0; i < packet->count; i++) {
        RFLiStoreData* raw = &packet->raw[i];
        if (RFL_iCheckValidRaw(&raw->data)) {
            if (idb->storedSize >= idb->size) {
                return RFLErrcode_DBFull;
            }
            RFLiConvertRaw2HRaw(&raw->data, &idb->data[idb->storedSize]);
            idb->storedSize++;
        }
    }

    if (idb->storedSize < idb->size) {
        return RFLErrcode_DBNodata;
    }
    return RFLErrcode_Success;
}
