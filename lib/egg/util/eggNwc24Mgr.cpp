#pragma explicit_zero_data on
extern "C" {
void ScnMdlEx_destroy(...);
void* lbl_802A31C8[4] __attribute__((aligned(8))) = {0, 0, (void*)ScnMdlEx_destroy, 0};
}
#pragma explicit_zero_data reset

#include <egg/core/eggHeap.hpp>
#include <rvl/os/os.h>
#include <rvl/os/osThread.h>

extern "C" {
int NWC24OpenLib(void* work);
int NWC24CloseLib();
int NWC24GetErrorCode();
int NWC24GetMyUserId(u64*);
int NWC24CheckUserId(u64);
int FUN_801dd044(void*);
int NWC24InitMsgObj(void*, u32);
int NWC24SetMsgToId(void*);
int NWC24SetMsgToAddr(void*, const void*, u32);
int NWC24SetMsgSubject(void*, const void*, u32);
int NWC24SetMsgText(void*, const void*, u32, u32, u32);
int NWC24SetMsgAttached(void*, const void*, u32, u32);
int NWC24SetMsgTag(void*, u32);
int NWC24SetMsgLedPatternRaw(void*, const void*);
int NWC24GetMsgType(const void*, void*);
int NWC24GetMsgFromId(const void*, void*);
int NWC24GetMsgNumTo(const void*, void*);
int NWC24GetMsgNumAttached(const void*, void*);
int NWC24GetMsgAttachedSize(const void*, u32, void*);
int NWC24GetMsgAttachedType(const void*, u32, void*);
int NWC24GetMsgDate(const void*, void*);
int NWC24GetMsgTag(const void*, void*);
int NWC24GetMsgId(const void*, void*);
int NWC24GetMsgAppId(const void*, void*);
int NWC24ReadMsgFromAddr(const void*, void*, u32);
int NWC24ReadMsgToId(const void*, u32, void*);
int NWC24ReadMsgToAddr(const void*, u32, void*, u32);
int NWC24ReadMsgSubject(const void*, void*, u32);
int NWC24ReadMsgText(const void*, void*, u32, void*, void*);
int NWC24ReadMsgAttached(const void*, u32, void*, u32);
int NWC24CommitMsg(void* msg);
int NWC24DeleteMsg(void*, u32);
int NWC24SetMsgAltName(void*, const void*, u32);
int NWC24SetMsgMBNoReply(void*, u32);
int NWC24SetMsgMBRegDate(void*, u32, u32, u32);
int NWC24SetMsgMBDelay(void*, u32);
int NWC24ReadMsgAltName(const void*, void*, u32);
int NWC24ReadMsgMBNoReply(const void* msg, int* out);
int NWC24ReadMsgMBRegDate(const void*, void*, void*, void*);
int NWC24ReadMsgMBDelay(const void*, void*);
int NWC24ReadFriendInfo(void*, u32);
int NWC24IsFriendInfoThere(u32 index);
int NWC24GetNumFriendInfos(u32*);
int FUN_801e51c8(void);
int NWC24SetSearchCondMsgBox(u32);
int NWC24SearchMsgs(void*, u32, void*, void*);
int fn_8023318C(int nwc24Result);
}

namespace EGG {

/// Owns something the manager created, deleted with it.
struct Nwc24Object {
    virtual ~Nwc24Object();
};

/// Wraps the WiiConnect24 library. Every call records its result and returns
/// one of a handful of statuses.
class Nwc24Mgr {
public:
    u8* mWork;          // 0x00
    int mErrorCode;     // 0x04
    int mResult;        // 0x08
    Nwc24Object* _0C;   // 0x0C
    Nwc24Object* _10;   // 0x10
    int mOpenCount;     // 0x14

    virtual ~Nwc24Mgr();
    virtual int open();
    virtual int close();
    virtual int getMyUserId(u64* userId);
    virtual int checkUserId(u64 userId);
    virtual int convUrlId(void* arg);
    virtual int initMsgObj(void* msg, u32 type);
    virtual int setMsgToId(void* msg);
    virtual int setMsgToAddr(void* msg, const void* addr, u32 len);
    virtual int setMsgSubject(void* msg, const void* text, u32 len);
    virtual int setMsgText(void* msg, const void* text, u32 len, u32 charset, u32 encoding);
    virtual int setMsgAttached(void* msg, const void* data, u32 size, u32 type);
    virtual int setMsgTag(void* msg, u32 tag);
    virtual int setMsgLedPattern(void* msg, const void* pattern);
    virtual int getMsgType(const void* msg, void* out);
    virtual int getMsgFromId(const void* msg, void* out);
    virtual int getMsgNumTo(const void* msg, void* out);
    virtual int getMsgNumAttached(const void* msg, void* out);
    virtual int getMsgAttachedSize(const void* msg, u32 index, void* out);
    virtual int getMsgAttachedType(const void* msg, u32 index, void* out);
    virtual int getMsgDate(const void* msg, void* out);
    virtual int getMsgTag(const void* msg, void* out);
    virtual int getMsgId(const void* msg, void* out);
    virtual int getMsgAppId(const void* msg, void* out);
    virtual int readMsgFromAddr(const void* msg, void* out, u32 size);
    virtual int readMsgToId(const void* msg, u32 index, void* out);
    virtual int readMsgToAddr(const void* msg, u32 index, void* out, u32 size);
    virtual int readMsgSubject(const void* msg, void* out, u32 size);
    virtual int readMsgText(const void* msg, void* out, u32 size, void* charset, void* encoding);
    virtual int readMsgAttached(const void* msg, u32 index, void* out, u32 size);
    virtual int commitMsg(void* msg);
    virtual int deleteMsg(void* msg, u32 arg);
    virtual int setMsgAltName(void* msg, const void* name, u32 len);
    virtual int setMsgMBNoReply(void* msg, u32 noReply);
    virtual int setMsgMBRegDate(void* msg, u32 year, u32 month, u32 day);
    virtual int setMsgMBDelay(void* msg, u32 delay);
    virtual int readMsgAltName(const void* msg, void* out, u32 size);
    virtual int readMsgMBNoReply(const void* msg, u8* out);
    virtual int readMsgMBRegDate(const void* msg, void* year, void* month, void* day);
    virtual int readMsgMBDelay(const void* msg, void* out);
    virtual int readFriendInfo(void* out, u32 index);
    virtual int isFriendInfoThere(u32 index, u8* out);
    virtual int getNumFriendInfos(u32* out);
    virtual int checkFriendList();
    virtual int setSearchCondMsgBox(u32 box);
    virtual int searchMsgs(void* ids, u32 max, void* count, void* out);

private:
    int setCommitResult(int result);
};

Nwc24Mgr::~Nwc24Mgr() {
    delete mWork;
    if (_0C != NULL) {
        delete _0C;
    }
    if (_10 != NULL) {
        delete _10;
    }
}

int Nwc24Mgr::open() {
    int status = 0;
    if (mOpenCount != 0) {
        mOpenCount++;
    } else {
        bool retry = true;
        u32 start = OSGetTick();
        while (retry) {
            int result = NWC24OpenLib(mWork);
            switch (result) {
            case 0:
            case -10:
                mErrorCode = 0;
                status = 0;
                retry = false;
                mResult = result;
                mOpenCount++;
                break;
            case -1:
            case -14:
            case -16:
            case -17:
            case -18:
            case -19:
            case -20:
            case -21:
            case -38:
            case -41:
            case -42:
            case -43:
            case -46:
            case -49:
                mErrorCode = NWC24GetErrorCode();
                status = 1;
                retry = false;
                mResult = result;
                break;
            case -22:
            case -26:
            case -29:
                if (OSTicksToSeconds(OSGetTick() - start) < 10) {
                    OSSleepTicks((OSTick)OS_TIMER_CLOCK);
                } else {
                    mErrorCode = NWC24GetErrorCode();
                    status = 1;
                    retry = false;
                    mResult = result;
                }
                break;
            case -5:
            case -23:
            case -27:
                mErrorCode = 0;
                status = 3;
                retry = false;
                mResult = result;
                break;
            default:
                mErrorCode = 0;
                status = 4;
                retry = false;
                mResult = result;
                break;
        }
        }
    }
    return status;
}

int Nwc24Mgr::close() {
    int status = 0;
    if (mOpenCount > 1) {
        mOpenCount--;
    } else {
        int result = NWC24CloseLib();
        switch (result) {
        case 0:
        case -9:
            mErrorCode = 0;
            status = 0;
            mResult = result;
            break;
        case -16:
        case -17:
        case -18:
        case -19:
        case -20:
        case -21:
        case -41:
        case -46:
            mErrorCode = 0;
            status = 2;
            mResult = result;
            break;
        default:
            mErrorCode = 0;
            status = 4;
            mResult = result;
            break;
        }
        mOpenCount = 0;
    }
    return status;
}

int Nwc24Mgr::getMyUserId(u64* userId) {
    int status;
    int result = NWC24GetMyUserId(userId);
    switch (result) {
    case 0:
        mErrorCode = 0;
        mResult = result;
        status = 0;
        break;
    default:
        mErrorCode = 0;
        mResult = result;
        status = 4;
        break;
    }
    return status;
}

int Nwc24Mgr::checkUserId(u64 userId) {
    int status;
    int result = NWC24CheckUserId(userId);
    switch (result) {
    case 0:
    case -35:
        mErrorCode = 0;
        mResult = result;
        status = 0;
        break;
    case -37:
        mErrorCode = 0;
        mResult = result;
        status = 2;
        break;
    default:
        mErrorCode = 0;
        mResult = result;
        status = 4;
        break;
    }
    return status;
}

int Nwc24Mgr::convUrlId(void* arg) {
    int status;
    int result = FUN_801dd044(arg);
    switch (result) {
    case 0:
        mErrorCode = 0;
        mResult = result;
        status = 0;
        break;
    case -39:
    case -32:
    case -31:
    case -6:
    case -1:
        mErrorCode = NWC24GetErrorCode();
        mResult = result;
        status = 1;
        break;
    case -9:
        mErrorCode = 0;
        mResult = result;
        status = 3;
        break;
    default:
        mErrorCode = 0;
        mResult = result;
        status = 4;
        break;
    }
    return status;
}

int Nwc24Mgr::initMsgObj(void* msg, u32 type) {
    int status;
    int result = NWC24InitMsgObj(msg, type);
    switch (result) {
    case 0:
        mErrorCode = 0;
        mResult = result;
        status = 0;
        break;
    case -3:
        mErrorCode = 0;
        mResult = result;
        status = 3;
        break;
    default:
        mErrorCode = 0;
        mResult = result;
        status = 4;
        break;
    }
    return status;
}

int Nwc24Mgr::setMsgToId(void* msg) {
    int status;
    int result = NWC24SetMsgToId(msg);
    switch (result) {
    case 0:
        mErrorCode = 0;
        mResult = result;
        status = 0;
        break;
    case -4:
    case -6:
    case -7:
        mErrorCode = 0;
        mResult = result;
        status = 3;
        break;
    default:
        mErrorCode = 0;
        mResult = result;
        status = 4;
        break;
    }
    return status;
}

int Nwc24Mgr::setMsgToAddr(void* msg, const void* addr, u32 len) {
    int status;
    int result = NWC24SetMsgToAddr(msg, addr, len);
    switch (result) {
    case 0:
        mErrorCode = 0;
        mResult = result;
        status = 0;
        break;
    case -4:
    case -5:
    case -6:
    case -7:
    case -8:
    case -25:
        mErrorCode = 0;
        mResult = result;
        status = 3;
        break;
    default:
        mErrorCode = 0;
        mResult = result;
        status = 4;
        break;
    }
    return status;
}

int Nwc24Mgr::setMsgSubject(void* msg, const void* text, u32 len) {
    int status;
    int result = NWC24SetMsgSubject(msg, text, len);
    switch (result) {
    case 0:
        mErrorCode = 0;
        mResult = result;
        status = 0;
        break;
    case -7:
    case -5:
    case -25:
        mErrorCode = 0;
        mResult = result;
        status = 3;
        break;
    default:
        mErrorCode = 0;
        mResult = result;
        status = 4;
        break;
    }
    return status;
}

int Nwc24Mgr::setMsgText(void* msg, const void* text, u32 len, u32 charset, u32 encoding) {
    int status;
    int result = NWC24SetMsgText(msg, text, len, charset, encoding);
    switch (result) {
    case 0:
        mErrorCode = 0;
        mResult = result;
        status = 0;
        break;
    case -25:
    case -24:
    case -7:
    case -3:
        mErrorCode = 0;
        mResult = result;
        status = 3;
        break;
    default:
        mErrorCode = 0;
        mResult = result;
        status = 4;
        break;
    }
    return status;
}

int Nwc24Mgr::setMsgAttached(void* msg, const void* data, u32 size, u32 type) {
    int status;
    int result = NWC24SetMsgAttached(msg, data, size, type);
    switch (result) {
    case 0:
        mErrorCode = 0;
        mResult = result;
        status = 0;
        break;
    case -3:
    case -5:
    case -6:
    case -7:
        mErrorCode = 0;
        mResult = result;
        status = 3;
        break;
    default:
        mErrorCode = 0;
        mResult = result;
        status = 4;
        break;
    }
    return status;
}

int Nwc24Mgr::setMsgTag(void* msg, u32 tag) {
    int status;
    int result = NWC24SetMsgTag(msg, tag);
    switch (result) {
    case 0:
        mErrorCode = 0;
        mResult = result;
        status = 0;
        break;
    case -7:
    case -4:
        mErrorCode = 0;
        mResult = result;
        status = 3;
        break;
    default:
        mErrorCode = 0;
        mResult = result;
        status = 4;
        break;
    }
    return status;
}

int Nwc24Mgr::setMsgLedPattern(void* msg, const void* pattern) {
    int status;
    int result = NWC24SetMsgLedPatternRaw(msg, pattern);
    switch (result) {
    case 0:
        mErrorCode = 0;
        mResult = result;
        status = 0;
        break;
    case -3:
    case -4:
    case -7:
        mErrorCode = 0;
        mResult = result;
        status = 3;
        break;
    default:
        mErrorCode = 0;
        mResult = result;
        status = 4;
        break;
    }
    return status;
}

int Nwc24Mgr::getMsgType(const void* msg, void* out) {
    int status;
    int result = NWC24GetMsgType(msg, out);
    switch (result) {
    case 0:
        mErrorCode = 0;
        mResult = result;
        status = 0;
        break;
    case -3:
        mErrorCode = 0;
        mResult = result;
        status = 3;
        break;
    default:
        mErrorCode = 0;
        mResult = result;
        status = 4;
        break;
    }
    return status;
}

int Nwc24Mgr::getMsgFromId(const void* msg, void* out) {
    int status;
    int result = NWC24GetMsgFromId(msg, out);
    switch (result) {
    case 0:
        mErrorCode = 0;
        mResult = result;
        status = 0;
        break;
    case -4:
        mErrorCode = 0;
        mResult = result;
        status = 3;
        break;
    default:
        mErrorCode = 0;
        mResult = result;
        status = 4;
        break;
    }
    return status;
}

int Nwc24Mgr::getMsgNumTo(const void* msg, void* out) {
    int status;
    int result = NWC24GetMsgNumTo(msg, out);
    switch (result) {
    case 0:
        mErrorCode = 0;
        mResult = result;
        status = 0;
        break;
    case -14:
        mErrorCode = 0;
        mResult = result;
        status = 3;
        break;
    default:
        mErrorCode = 0;
        mResult = result;
        status = 4;
        break;
    }
    return status;
}

int Nwc24Mgr::getMsgNumAttached(const void* msg, void* out) {
    int status;
    int result = NWC24GetMsgNumAttached(msg, out);
    switch (result) {
    case 0:
        mErrorCode = 0;
        mResult = result;
        status = 0;
        break;
    case -14:
        mErrorCode = 0;
        mResult = result;
        status = 3;
        break;
    default:
        mErrorCode = 0;
        mResult = result;
        status = 4;
        break;
    }
    return status;
}

int Nwc24Mgr::getMsgAttachedSize(const void* msg, u32 index, void* out) {
    int status;
    int result = NWC24GetMsgAttachedSize(msg, index, out);
    switch (result) {
    case 0:
        mErrorCode = 0;
        mResult = result;
        status = 0;
        break;
    case -3:
        mErrorCode = 0;
        mResult = result;
        status = 3;
        break;
    default:
        mErrorCode = 0;
        mResult = result;
        status = 4;
        break;
    }
    return status;
}

int Nwc24Mgr::getMsgAttachedType(const void* msg, u32 index, void* out) {
    int status;
    int result = NWC24GetMsgAttachedType(msg, index, out);
    switch (result) {
    case 0:
        mErrorCode = 0;
        mResult = result;
        status = 0;
        break;
    case -3:
        mErrorCode = 0;
        mResult = result;
        status = 3;
        break;
    default:
        mErrorCode = 0;
        mResult = result;
        status = 4;
        break;
    }
    return status;
}

int Nwc24Mgr::getMsgDate(const void* msg, void* out) {
    int status;
    int result = NWC24GetMsgDate(msg, out);
    switch (result) {
    case 0:
        mErrorCode = 0;
        mResult = result;
        status = 0;
        break;
    default:
        mErrorCode = 0;
        mResult = result;
        status = 4;
        break;
    }
    return status;
}

int Nwc24Mgr::getMsgTag(const void* msg, void* out) {
    int status;
    int result = NWC24GetMsgTag(msg, out);
    switch (result) {
    case 0:
        mErrorCode = 0;
        mResult = result;
        status = 0;
        break;
    default:
        mErrorCode = 0;
        mResult = result;
        status = 4;
        break;
    }
    return status;
}

int Nwc24Mgr::getMsgId(const void* msg, void* out) {
    int status;
    int result = NWC24GetMsgId(msg, out);
    switch (result) {
    case 0:
        mErrorCode = 0;
        mResult = result;
        status = 0;
        break;
    default:
        mErrorCode = 0;
        mResult = result;
        status = 4;
        break;
    }
    return status;
}

int Nwc24Mgr::getMsgAppId(const void* msg, void* out) {
    int status;
    int result = NWC24GetMsgAppId(msg, out);
    switch (result) {
    case 0:
        mErrorCode = 0;
        mResult = result;
        status = 0;
        break;
    default:
        mErrorCode = 0;
        mResult = result;
        status = 4;
        break;
    }
    return status;
}

int Nwc24Mgr::readMsgFromAddr(const void* msg, void* out, u32 size) {
    int status;
    int result = NWC24ReadMsgFromAddr(msg, out, size);
    switch (result) {
    case 0:
        mErrorCode = 0;
        mResult = result;
        status = 0;
        break;
    case -16:
    case -17:
    case -18:
    case -19:
    case -20:
    case -21:
    case -41:
    case -46:
        mErrorCode = 0;
        mResult = result;
        status = 2;
        break;
    case -3:
    case -4:
    case -5:
    case -7:
    case -8:
    case -9:
        mErrorCode = 0;
        mResult = result;
        status = 3;
        break;
    default:
        mErrorCode = 0;
        mResult = result;
        status = 4;
        break;
    }
    return status;
}

int Nwc24Mgr::readMsgToId(const void* msg, u32 index, void* out) {
    int status;
    int result = NWC24ReadMsgToId(msg, index, out);
    switch (result) {
    case 0:
        mErrorCode = 0;
        mResult = result;
        status = 0;
        break;
    case -16:
    case -17:
    case -18:
    case -19:
    case -20:
    case -21:
    case -41:
    case -46:
        mErrorCode = 0;
        mResult = result;
        status = 2;
        break;
    case -4:
    case -5:
    case -7:
    case -8:
    case -9:
    case -13:
    case -24:
        mErrorCode = 0;
        mResult = result;
        status = 3;
        break;
    default:
        mErrorCode = 0;
        mResult = result;
        status = 4;
        break;
    }
    return status;
}

int Nwc24Mgr::readMsgToAddr(const void* msg, u32 index, void* out, u32 size) {
    int status;
    int result = NWC24ReadMsgToAddr(msg, index, out, size);
    switch (result) {
    case 0:
        mErrorCode = 0;
        mResult = result;
        status = 0;
        break;
    case -16:
    case -17:
    case -18:
    case -19:
    case -20:
    case -21:
    case -41:
    case -46:
        mErrorCode = NWC24GetErrorCode();
        mResult = result;
        status = 2;
        break;
    case -4:
    case -5:
    case -7:
    case -8:
    case -9:
    case -13:
        mErrorCode = 0;
        mResult = result;
        status = 3;
        break;
    default:
        mErrorCode = 0;
        mResult = result;
        status = 4;
        break;
    }
    return status;
}

int Nwc24Mgr::readMsgSubject(const void* msg, void* out, u32 size) {
    int status;
    int result = NWC24ReadMsgSubject(msg, out, size);
    switch (result) {
    case 0:
        mErrorCode = 0;
        mResult = result;
        status = 0;
        break;
    case -16:
    case -17:
    case -18:
    case -19:
    case -20:
    case -21:
    case -41:
    case -46:
        mErrorCode = NWC24GetErrorCode();
        mResult = result;
        status = 2;
        break;
    case -5:
    case -7:
    case -8:
    case -9:
        mErrorCode = 0;
        mResult = result;
        status = 3;
        break;
    default:
        mErrorCode = 0;
        mResult = result;
        status = 4;
        break;
    }
    return status;
}

int Nwc24Mgr::readMsgText(const void* msg, void* out, u32 size, void* charset, void* encoding) {
    int status;
    int result = NWC24ReadMsgText(msg, out, size, charset, encoding);
    switch (result) {
    case 0:
        mErrorCode = 0;
        mResult = result;
        status = 0;
        break;
    case -16:
    case -17:
    case -18:
    case -19:
    case -20:
    case -21:
    case -41:
    case -46:
        mErrorCode = NWC24GetErrorCode();
        mResult = result;
        status = 2;
        break;
    case -4:
    case -5:
    case -7:
    case -8:
    case -9:
        mErrorCode = 0;
        mResult = result;
        status = 3;
        break;
    default:
        mErrorCode = 0;
        mResult = result;
        status = 4;
        break;
    }
    return status;
}

int Nwc24Mgr::readMsgAttached(const void* msg, u32 index, void* out, u32 size) {
    int status;
    int result = NWC24ReadMsgAttached(msg, index, out, size);
    switch (result) {
    case 0:
        mErrorCode = 0;
        mResult = result;
        status = 0;
        break;
    case -16:
    case -17:
    case -18:
    case -19:
    case -20:
    case -21:
    case -41:
    case -46:
        mErrorCode = 0;
        mResult = result;
        status = 2;
        break;
    case -5:
    case -7:
    case -9:
    case -13:
    case -14:
        mErrorCode = 0;
        mResult = result;
        status = 3;
        break;
    default:
        mErrorCode = 0;
        mResult = result;
        status = 4;
        break;
    }
    return status;
}

int Nwc24Mgr::setCommitResult(int result) {
    int status;
    switch (result) {
    case 0:
        mErrorCode = 0;
        mResult = result;
        status = 0;
        break;
    case -16:
    case -17:
    case -18:
    case -19:
    case -20:
    case -21:
    case -38:
    case -41:
    case -46:
        mErrorCode = NWC24GetErrorCode();
        mResult = result;
        status = 2;
        break;
    case -3:
    case -5:
    case -6:
    case -7:
    case -8:
    case -9:
    case -11:
    case -24:
        mErrorCode = 0;
        mResult = result;
        status = 3;
        break;
    default:
        mErrorCode = 0;
        mResult = result;
        status = 4;
        break;
    }
    return status;
}

int Nwc24Mgr::commitMsg(void* msg) {
    return setCommitResult(NWC24CommitMsg(msg));
}

int Nwc24Mgr::deleteMsg(void* msg, u32 arg) {
    int status;
    int result = NWC24DeleteMsg(msg, arg);
    switch (result) {
    case 0:
        mErrorCode = 0;
        mResult = result;
        status = 0;
        break;
    case -1:
    case -16:
    case -17:
    case -18:
    case -19:
    case -20:
    case -21:
    case -41:
    case -46:
        mErrorCode = 0;
        mResult = result;
        status = 2;
        break;
    case -3:
    case -7:
    case -9:
    case -13:
    case -27:
        mErrorCode = 0;
        mResult = result;
        status = 3;
        break;
    default:
        mErrorCode = 0;
        mResult = result;
        status = 4;
        break;
    }
    return status;
}

int Nwc24Mgr::setMsgAltName(void* msg, const void* name, u32 len) {
    int status;
    int result = NWC24SetMsgAltName(msg, name, len);
    switch (result) {
    case 0:
        mErrorCode = 0;
        mResult = result;
        status = 0;
        break;
    case -3:
    case -4:
    case -5:
    case -6:
    case -7:
        mErrorCode = 0;
        mResult = result;
        status = 3;
        break;
    default:
        mErrorCode = 0;
        mResult = result;
        status = 4;
        break;
    }
    return status;
}

int Nwc24Mgr::setMsgMBNoReply(void* msg, u32 noReply) {
    int status;
    int result = NWC24SetMsgMBNoReply(msg, noReply);
    switch (result) {
    case 0:
        mErrorCode = 0;
        mResult = result;
        status = 0;
        break;
    case -7:
    case -4:
        mErrorCode = 0;
        mResult = result;
        status = 3;
        break;
    default:
        mErrorCode = 0;
        mResult = result;
        status = 4;
        break;
    }
    return status;
}

int Nwc24Mgr::setMsgMBRegDate(void* msg, u32 year, u32 month, u32 day) {
    int status;
    int result = NWC24SetMsgMBRegDate(msg, year, month, day);
    switch (result) {
    case 0:
        mErrorCode = 0;
        mResult = result;
        status = 0;
        break;
    case -3:
        mErrorCode = 0;
        mResult = result;
        status = 2;
        break;
    case -7:
    case -4:
        mErrorCode = 0;
        mResult = result;
        status = 3;
        break;
    default:
        mErrorCode = 0;
        mResult = result;
        status = 4;
        break;
    }
    return status;
}

int Nwc24Mgr::setMsgMBDelay(void* msg, u32 delay) {
    int status;
    int result = NWC24SetMsgMBDelay(msg, delay);
    switch (result) {
    case 0:
        mErrorCode = 0;
        mResult = result;
        status = 0;
        break;
    case -7:
    case -4:
        mErrorCode = 0;
        mResult = result;
        status = 3;
        break;
    default:
        mErrorCode = 0;
        mResult = result;
        status = 4;
        break;
    }
    return status;
}

int Nwc24Mgr::readMsgAltName(const void* msg, void* out, u32 size) {
    int status;
    int result = NWC24ReadMsgAltName(msg, out, size);
    switch (result) {
    case 0:
        mErrorCode = 0;
        mResult = result;
        status = 0;
        break;
    case -16:
    case -17:
    case -18:
    case -19:
    case -20:
    case -21:
    case -41:
    case -46:
        mErrorCode = NWC24GetErrorCode();
        mResult = result;
        status = 2;
        break;
    case -7:
    case -8:
    case -9:
        mErrorCode = 0;
        mResult = result;
        status = 3;
        break;
    default:
        mErrorCode = 0;
        mResult = result;
        status = 4;
        break;
    }
    return status;
}

int Nwc24Mgr::readMsgMBNoReply(const void* msg, u8* out) {
    int status;
    int noReply = 0;
    int result = NWC24ReadMsgMBNoReply(msg, &noReply);
    switch (result) {
    case 0:
        if (noReply != 0) {
            *out = 1;
        }
        mErrorCode = 0;
        mResult = result;
        status = 0;
        break;
    case -16:
    case -17:
    case -18:
    case -19:
    case -20:
    case -21:
    case -41:
    case -46:
        mErrorCode = NWC24GetErrorCode();
        mResult = result;
        status = 2;
        break;
    case -9:
    case -7:
        mErrorCode = 0;
        mResult = result;
        status = 3;
        break;
    default:
        mErrorCode = 0;
        mResult = result;
        status = 4;
        break;
    }
    return status;
}

int Nwc24Mgr::readMsgMBRegDate(const void* msg, void* year, void* month, void* day) {
    int status;
    int result = NWC24ReadMsgMBRegDate(msg, year, month, day);
    switch (result) {
    case 0:
        mErrorCode = 0;
        mResult = result;
        status = 0;
        break;
    case -16:
    case -17:
    case -18:
    case -19:
    case -20:
    case -21:
    case -41:
    case -46:
        mErrorCode = NWC24GetErrorCode();
        mResult = result;
        status = 2;
        break;
    case -7:
    case -9:
    case -24:
        mErrorCode = 0;
        mResult = result;
        status = 3;
        break;
    default:
        mErrorCode = 0;
        mResult = result;
        status = 4;
        break;
    }
    return status;
}

int Nwc24Mgr::readMsgMBDelay(const void* msg, void* out) {
    int status;
    int result = NWC24ReadMsgMBDelay(msg, out);
    switch (result) {
    case 0:
        mErrorCode = 0;
        mResult = result;
        status = 0;
        break;
    case -16:
    case -17:
    case -18:
    case -19:
    case -20:
    case -21:
    case -41:
    case -46:
        mErrorCode = NWC24GetErrorCode();
        mResult = result;
        status = 2;
        break;
    case -7:
    case -9:
    case -24:
        mErrorCode = 0;
        mResult = result;
        status = 3;
        break;
    default:
        mErrorCode = 0;
        mResult = result;
        status = 4;
        break;
    }
    return status;
}

int Nwc24Mgr::readFriendInfo(void* out, u32 index) {
    int status;
    int result = NWC24ReadFriendInfo(out, index);
    switch (result) {
    case 0:
        mErrorCode = 0;
        mResult = result;
        status = 0;
        break;
    case -14:
    case -16:
    case -17:
    case -18:
    case -19:
    case -20:
    case -21:
    case -41:
    case -46:
        mErrorCode = 0;
        mResult = result;
        status = 2;
        break;
    case -3:
    case -5:
    case -9:
    case -23:
    case -27:
        mErrorCode = 0;
        mResult = result;
        status = 3;
        break;
    default:
        mErrorCode = 0;
        mResult = result;
        status = 4;
        break;
    }
    return status;
}

int Nwc24Mgr::isFriendInfoThere(u32 index, u8* out) {
    int status;
    int result = NWC24IsFriendInfoThere(index);
    switch (result) {
    case 1:
        *out = 1;
        mErrorCode = 0;
        mResult = result;
        status = 0;
        break;
    case 0:
        *out = 0;
        mErrorCode = 0;
        mResult = result;
        status = 0;
        break;
    case -14:
    case -16:
    case -17:
    case -18:
    case -19:
    case -20:
    case -21:
    case -41:
    case -46:
        mErrorCode = 0;
        mResult = result;
        status = 2;
        break;
    case -3:
    case -9:
    case -27:
        mErrorCode = 0;
        mResult = result;
        status = 3;
        break;
    default:
        mErrorCode = 0;
        mResult = result;
        status = 4;
        break;
    }
    return status;
}

int Nwc24Mgr::getNumFriendInfos(u32* out) {
    int status;
    int result = NWC24GetNumFriendInfos(out);
    switch (result) {
    case 0:
        mErrorCode = 0;
        mResult = result;
        status = 0;
        break;
    case -14:
    case -16:
    case -17:
    case -18:
    case -19:
    case -20:
    case -21:
    case -41:
    case -46:
        mErrorCode = 0;
        mResult = result;
        status = 2;
        break;
    case -9:
    case -27:
        mErrorCode = 0;
        mResult = result;
        status = 3;
        break;
    default:
        mErrorCode = 0;
        mResult = result;
        status = 4;
        break;
    }
    return status;
}

int Nwc24Mgr::checkFriendList() {
    int status;
    int result = FUN_801e51c8();
    switch (result) {
    case 0:
        mErrorCode = 0;
        mResult = result;
        status = 0;
        break;
    case -9:
        mErrorCode = 0;
        mResult = result;
        status = 3;
        break;
    default:
        mErrorCode = 0;
        mResult = result;
        status = 4;
        break;
    }
    return status;
}

int Nwc24Mgr::setSearchCondMsgBox(u32 box) {
    int status;
    int result = NWC24SetSearchCondMsgBox(box);
    switch (result) {
    case 0:
        mErrorCode = 0;
        mResult = result;
        status = 0;
        break;
    case -9:
    case -3:
        mErrorCode = 0;
        mResult = result;
        status = 3;
        break;
    default:
        mErrorCode = 0;
        mResult = result;
        status = 4;
        break;
    }
    return status;
}

int Nwc24Mgr::searchMsgs(void* ids, u32 max, void* count, void* out) {
    int status;
    int result = NWC24SearchMsgs(ids, max, count, out);
    switch (result) {
    case 0:
        mErrorCode = 0;
        mResult = result;
        status = 0;
        break;
    case -16:
    case -17:
    case -18:
    case -19:
    case -20:
    case -21:
    case -41:
    case -46:
        mErrorCode = 0;
        mResult = result;
        status = 2;
        break;
    case -9:
    case -5:
        mErrorCode = 0;
        mResult = result;
        status = 3;
        break;
    default:
        mErrorCode = 0;
        mResult = result;
        status = 4;
        break;
    }
    return status;
}

} // namespace EGG

extern "C" {

/// The status of the last call made through the manager.
int fn_80233184(EGG::Nwc24Mgr* mgr) {
    return fn_8023318C(mgr->mResult);
}

/// The status a NWC24 result stands for.
int fn_8023318C(int nwc24Result) {
    switch (nwc24Result) {
    case 0:
        return 0;
    case -1:
    case -42:
        return 5;
    case -2:
    case -3:
    case -4:
    case -5:
    case -6:
    case -7:
    case -8:
    case -9:
    case -10:
    case -11:
    case -12:
    case -13:
    case -15:
    case -22:
    case -23:
    case -24:
    case -25:
    case -26:
    case -27:
    case -28:
    case -29:
    case -30:
    case -32:
    case -34:
    case -35:
    case -36:
    case -37:
    case -40:
    case -41:
    case -44:
    case -45:
    case -47:
    case -48:
        return 1;
    case -49:
        return 4;
    case -14:
    case -16:
    case -17:
    case -18:
    case -19:
    case -20:
    case -21:
    case -43:
    case -46:
        return 3;
    case -38:
        return 7;
    case -31:
    case -33:
        return 2;
    case -39:
        return 6;
    default:
        return 1;
    }
}

int KeepErrorSuspendSched(int status) {
    switch (status) {
    case 4:
    case 5:
    case 7:
        return 1;
    default:
        return 0;
    }
}
}
