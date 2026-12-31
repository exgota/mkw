typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef long long s64;

static const s32 sCourseIds[32] = {
    0x08, 0x01, 0x02, 0x04, 0x00, 0x05, 0x06, 0x07,
    0x09, 0x0F, 0x03, 0x0B, 0x0A, 0x0E, 0x0C, 0x0D,
    0x1F, 0x19, 0x18, 0x1E, 0x1B, 0x1A, 0x1D, 0x1C,
    0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
};
extern "C" const u16 lbl_1_rodata_708;
extern "C" const u16 lbl_1_rodata_70A;

extern "C" s32 OSReceiveMessage(void* queue, void* msg, s32 flags);
extern "C" s32 OSSendMessage(void* queue, void* msg, s32 flags);
extern "C" void OSSleepTicks(s64 ticks);
extern "C" s32 VFUnmountDrive(s32 drive);
extern "C" s32 VFGetLastDeviceError(s32 drive);
extern "C" s32 VFCloseFile(void* file);
extern "C" s32 VFSeekFile(void* file);
extern "C" const char* sFileOpenModes[6] = {"r", "w", "a", "r+", "w+", "a+"};
extern "C" s32 VFMountDriveNANDFlashEx(s32 drive, void* work);
extern "C" void* VFOpenFile(const char* path, const char* mode, s32 flags);
extern "C" s32 VFGetLastError(void);
extern "C" s32 VFSeekFile2(void* file, s32 offset, s32 origin);
extern "C" s32 VFReadFile(void* file, void* buf, u32 size, u32* readSize);

static inline u32 ticksPerMs(void) {
    return ((*(u32*)0x800000F8) >> 2) / 1000;
}

static inline void sleepDelay(u16 delay) {
    OSSleepTicks((s64)delay * ticksPerMs());
}

extern "C" s32 getSlotForCourseId(s32 courseId) {
    const s32* course = sCourseIds;
    for (s32 i = 0; i < 32; i++, course++) {
        if (courseId == *course) return i;
    }
    return -1;
}

extern "C" s32 getTrackIdForSlot(u16 slot) {
    if (slot >= 32) {
        return 8;
    }
    return sCourseIds[slot];
}

extern "C" s32 fn_1_42AE4(s32 drive, void* work) {
    s32 done;
    s32 result;
    s32 retry;
    u16 delay;
    u16 maxRetries;
    s32 err;

    retry = 0;
    delay = lbl_1_rodata_70A;
    maxRetries = lbl_1_rodata_708;
    done = 1;
    result = 8;

    while (retry < maxRetries) {
        err = VFMountDriveNANDFlashEx(drive, work);
        switch (err) {
        case 0:
        case 0xB005:
            result = 0;
            break;
        case 0xB006:
            result = 3;
            break;
        case 0xB001:
            result = 4;
            break;
        case 0x17:
        case 0x18:
            result = 2;
            break;
        case 5:
            switch (VFGetLastDeviceError(drive)) {
            case 0:
                result = 0;
                break;
            case -2:
            case -3:
                if (retry >= maxRetries) {
                    result = 2;
                } else {
                    done = 0;
                }
                break;
            case -1:
                result = 3;
                break;
            case -12:
                result = 4;
                break;
            case -8:
            case -10:
            case -64:
            case -128:
                result = 8;
                break;
            }
            break;
        }

        if (done) {
            break;
        }
        sleepDelay(delay);
        retry++;
    }
    return result;
}

extern "C" s32 fn_1_42C84(s32 drive) {
    u16 maxRetries;
    u16 delay;
    s32 done;
    s32 result;
    s32 retry;

    retry = 0;
    done = 1;
    result = 8;
    delay = lbl_1_rodata_70A;
    maxRetries = lbl_1_rodata_708;

    while (retry < maxRetries) {
        s32 err = VFUnmountDrive(drive);
        switch (err) {
        case 0:
            result = 0;
            break;
        case 13:
            result = 2;
            break;
        case 0xB001:
            result = 4;
            break;
        case 5: {
            s32 devErr = VFGetLastDeviceError(drive);
            if ((u32)(devErr + 3) <= 1) {
                goto unmountRetry;
            }
            if (devErr == 0) {
                goto unmountDevOk;
            }
            if (devErr == -4) {
                goto unmountDevFatal;
            }
            if (devErr == -1) {
                goto unmountDevIo;
            }
            goto unmountSharedFail;
        unmountDevOk:
            result = 0;
            break;
        unmountRetry:
            if (retry >= maxRetries) {
                result = 2;
            } else {
                done = 0;
            }
            break;
        unmountDevFatal:
            result = 6;
            break;
        unmountDevIo:
            result = 3;
            break;
        unmountSharedFail:
            result = 8;
            break;
        }
        }

        if (done) {
            break;
        }
        sleepDelay(delay);
        retry++;
    }
    return result;
}

extern "C" s32 fn_1_42DCC(s32 drive, const char* path, void** outFile, s32 mode) {
    s32 done;
    s32 result;
    s32 retry;
    u16 delay;
    u16 maxRetries;
    s32 err;
    void* file;

    retry = 0;
    delay = lbl_1_rodata_70A;
    maxRetries = lbl_1_rodata_708;
    done = 1;
    result = 8;

    while (retry < maxRetries) {
        file = VFOpenFile(path, sFileOpenModes[mode], 0);
        err = VFGetLastError();
        switch (err) {
        case 0:
            *outFile = file;
            result = 0;
            break;
        case 2:
            result = 4;
            break;
        case 0xB006:
        case 0x15:
            result = 3;
            break;
        case 0x17:
        case 0x18:
            result = 2;
            break;
        case 5:
            switch (VFGetLastDeviceError(drive)) {
            case -2:
            case -3:
                if (retry >= maxRetries) {
                    result = 2;
                } else {
                    done = 0;
                }
                break;
            case -4:
                result = 6;
                break;
            case -15:
            case -5:
            case -1:
                result = 3;
                break;
            default:
                result = 8;
                break;
            }
            break;
        default:
            result = 8;
            break;
        }

        if (done) {
            break;
        }
        sleepDelay(delay);
        retry++;
    }
    return result;
}

extern "C" s32 fn_1_42F60(s32 drive, void* file, void* buf, u32 size, s32 offset) {
    s32 result;
    s32 done;
    s32 retry;
    u16 delay;
    u16 maxRetries;
    s32 err;
    u32 readSize;

    retry = 0;
    delay = lbl_1_rodata_70A;
    maxRetries = lbl_1_rodata_708;
    done = 1;
    result = 8;

    while (retry < maxRetries) {
        err = VFSeekFile2(file, offset, 0);
        switch (err) {
        case 0:
            result = 0;
            break;
        case 5:
            switch (VFGetLastDeviceError(drive)) {
            case -2:
            case -3:
                if (retry >= maxRetries) {
                    result = 2;
                } else {
                    done = 0;
                }
                break;
            case -4:
                result = 6;
                break;
            case -15:
            case -5:
            case -1:
                result = 3;
                break;
            default:
                result = 8;
                break;
            }
            break;
        default:
            result = 8;
            break;
        }

        if (done) {
            break;
        }
        sleepDelay(delay);
        retry++;
    }

    if (result != 0) {
        return result;
    }

    {
        s32 retry2;
        s32 result2;
        s32 done2;

        retry2 = 0;
        done2 = 1;
        result2 = 8;

        while (retry2 < maxRetries) {
            err = VFReadFile(file, buf, size, &readSize);
            switch (err) {
            case 0:
                result2 = 0;
                break;
            case 5:
                switch (VFGetLastDeviceError(drive)) {
                case -2:
                case -3:
                    if (retry2 >= maxRetries) {
                        result2 = 2;
                    } else {
                        done2 = 0;
                    }
                    break;
                case -4:
                    result2 = 6;
                    break;
                case -15:
                case -5:
                case -1:
                    result2 = 3;
                    break;
                default:
                    result2 = 8;
                    break;
                }
                break;
            default:
                result2 = 8;
                break;
            }

            if (done2) {
                break;
            }
            sleepDelay(delay);
            retry2++;
        }

        return result2;
    }
}

extern "C" s32 fn_1_431B0(s32 drive, void* file) {
    s32 done;
    s32 result;
    s32 retry;
    s32 err;

    done = 1;
    result = 8;
    err = VFCloseFile(file);
    retry = 0;

    while (retry < lbl_1_rodata_708) {
        switch (err) {
        case 0:
            result = 0;
            break;
        case 5: {
            s32 devErr = VFGetLastDeviceError(drive);
            if ((u32)(devErr + 3) <= 1) {
                goto closeRetry;
            }
            if (devErr == -4) {
                goto closeFatal;
            }
            if (devErr == -15) {
                goto closeIo;
            }
            if (devErr == -5) {
                goto closeIo;
            }
            if (devErr == -1) {
                goto closeIo;
            }
            goto closeSharedFail;
        closeRetry:
            if (retry >= lbl_1_rodata_708) {
                result = 2;
            } else {
                done = 0;
            }
            break;
        closeFatal:
            result = 6;
            break;
        closeIo:
            result = 3;
            break;
        closeSharedFail:
            result = 8;
            break;
        }
        }

        if (done) {
            break;
        }
        sleepDelay(lbl_1_rodata_70A);
        retry++;
    }
    return result;
}

extern "C" s32 fn_1_432D8(void* file) {
    s32 done;
    s32 result;
    s32 retry;
    u16 delay;
    u16 maxRetries;
    s32 err;

    retry = 0;
    delay = lbl_1_rodata_70A;
    maxRetries = lbl_1_rodata_708;
    done = 1;
    result = 8;

    while (retry < maxRetries) {
        err = VFSeekFile(file);
        switch (err) {
        case 0:
        case -12:
            result = 0;
            break;
        case -2:
        case -3:
            if (retry >= maxRetries) {
                result = 2;
            } else {
                done = 0;
            }
            break;
        case -4:
            result = 6;
            break;
        case -1:
        case -5:
        case -15:
            result = 3;
            break;
        default:
            result = 8;
            break;
        }

        if (done) {
            break;
        }
        sleepDelay(delay);
        retry++;
    }
    return result;
}
