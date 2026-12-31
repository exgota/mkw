typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;

namespace System {

enum CourseId {};

class UnlockFlags {
public:
    void* vtable;
    u8 bits[0x10];
    void reset();
    int get(int index) const;
};

class LeaderboardEntry {
public:
    u8 pad00[0x50];
    u16 minutes;
    u8 seconds;
    u8 pad53;
    u16 millis;
    u8 hasTime;
};

class License {
public:
    LeaderboardEntry* getCourseLeaderboardEntry(unsigned long, CourseId);
    struct Cup {
        u8 pad00[0x56];
        u8 hasRecord;
        u8 pad57[0x64 - 0x57];
        s32 trophy;
        u8 pad68[0x8];
    };
    u8 pad00[0x20];
    Cup cups[4][8];
    u8 padE20[0x8FF8 - 0xE20];
    UnlockFlags unlockFlags;
};

class SaveDataManager {
public:
    static SaveDataManager* spInstance;
    void getUnlockFlagsUnion(UnlockFlags* flags) const;
    u8 pad00[0x36];
    s16 currentLicense;
};

static inline License* getCurLicense() {
    SaveDataManager* mgr = SaveDataManager::spInstance;
    if (mgr->currentLicense >= 0) {
        return (License*)((u8*)mgr + 0x38 + (u8)mgr->currentLicense * 0x93F0);
    }
    return 0;
}

} // namespace System

extern "C" u8 __vt__Q26System11UnlockFlags[];

static inline void initUnlockFlags(System::UnlockFlags* flags) {
    flags->vtable = __vt__Q26System11UnlockFlags;
    flags->reset();
}

extern "C" int IsVehicleTypeUnlocked(int vehicleType, int fromUnion) {
    if (fromUnion != 0) {
        System::UnlockFlags flags;
        initUnlockFlags(&flags);
        System::SaveDataManager::spInstance->getUnlockFlagsUnion(&flags);
        return flags.get(vehicleType);
    }
    System::License* license = System::getCurLicense();
    return license->unlockFlags.get(vehicleType);
}

extern "C" int fn_1_3F820(int cupType, int locked) {
    if (locked == 0) {
        goto out;
    }
    cupType = 3;
out:
    return cupType;
}

extern "C" int GetCupType(int character, int cup) {
    System::License* license = System::getCurLicense();
    s32 cupOff = cup * 0x380;
    s32 charOff = character * 0x70;
    u8* record = (u8*)license + cupOff;
    record += charOff;
    if (record[0x76] != 0) {
        return *(s32*)(record + 0x84);
    }
    return 3;
}

static const s32 sCharacterUnlockFlags[26] = {
    -1, -1, -1, -1,  2,  0, -1, -1,
    -1, -1, -1, -1,  3,  1, -1,  6,
    -1,  7,  4,  9,  5,  8, 10, 11,
    12, 13,
};

static const s32 sKartUnlockFlags[36] = {
    -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
    -1,   0x22, 0x25, 0x28, 0x23, 0x26, 0x29, 0x24,
    0x27, 0x2A, -1,   -1,   -1,   -1,   -1,   -1,
    -1,   -1,   -1,   0x2B, 0x2E, 0x31, 0x2C, 0x2F,
    0x32, 0x2D, 0x30, 0x33,
};

static inline int checkUnlock(int flagId, int fromUnion) {
    return IsVehicleTypeUnlocked(flagId, fromUnion);
}

extern "C" int IsCupUnlocked(int cup, int engineClass, int mirror, int fromUnion) {
    int result = 0;
    int cc = fn_1_3F820(engineClass, mirror);
    switch (cup) {
    case 0:
    case 1:
    case 4:
    case 5:
        result = 1;
        break;
    case 2:
        result = checkUnlock(cc + 0xE, fromUnion);
        break;
    case 3:
        result = checkUnlock(cc + 0x12, fromUnion);
        break;
    case 6:
        result = checkUnlock(cc + 0x16, fromUnion);
        break;
    case 7:
        result = checkUnlock(cc + 0x1A, fromUnion);
        break;
    }
    return result;
}

extern "C" int characterIsUnlocked(int character, int fromUnion) {
    int result = 1;
    switch (character) {
    case 4:
    case 5:
    case 12:
    case 13:
    case 15:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
        result = checkUnlock(sCharacterUnlockFlags[character], fromUnion);
        break;
    case 24:
    case 25:
    case 30:
    case 31:
    case 36:
    case 37:
        result = checkUnlock(0xC, fromUnion);
        break;
    case 26:
    case 27:
    case 32:
    case 33:
    case 38:
    case 39:
        result = checkUnlock(0xD, fromUnion);
        break;
    }
    return result;
}

extern "C" int IsKartUnlocked(int kartId, int fromUnion) {
    int result = 1;
    if ((u32)(kartId - 9) <= 8 || (u32)(kartId - 0x1B) <= 8) {
        int flagId = sKartUnlockFlags[kartId];
        int unlocked;
        if (fromUnion != 0) {
            System::UnlockFlags flags;
            initUnlockFlags(&flags);
            System::SaveDataManager::spInstance->getUnlockFlagsUnion(&flags);
            unlocked = flags.get(flagId);
        } else {
            System::License* license = System::getCurLicense();
            unlocked = license->unlockFlags.get(flagId);
        }
        result = unlocked;
    }
    return result;
}

extern "C" int fn_1_3FDF0(int value) {
    if (value != 0 && (u32)value < 4) {
        return 1;
    }
    return 0;
}

static inline int getTrophy(int cup, int cc) {
    const System::License::Cup& record = System::getCurLicense()->cups[cc][cup];
    return record.hasRecord ? record.trophy : 3;
}

extern "C" int fn_1_3FE10(int cup, int engineClass, int mirror, int rank) {
    if (rank == 0 || (u32)rank > 3) {
        return 0;
    }
    int result = 0;
    int cc = fn_1_3F820(engineClass, mirror);
    if ((u32)rank == 1) {
        if (System::getCurLicense()->unlockFlags.get(0x38)) {
            if (cup == 3 || cup == 7) {
                result = 2;
            }
        } else {
            bool missing = false;
            for (u32 c = 0; c < 8; c++) {
                for (u32 e = 0; e < 4; e++) {
                    if (getTrophy(c, e) != 0) {
                        missing = true;
                        break;
                    }
                }
                if (missing) {
                    break;
                }
            }
            if (!missing) {
                result = 2;
            }
        }
    }
    if (result == 0 && (cup == 3 || cup == 7)) {
        if (getTrophy(3, cc) != 3 && getTrophy(7, cc) != 3) {
            result = 1;
        }
    }
    return result;
}

struct StaffTimes {
    u32 times[32];
};

extern "C" int isFastStaffGhostUnlocked(System::CourseId courseId) {
    static const StaffTimes sFastStaffGhostTimes = {{
        0x000188B0, 0x00016FD0, 0x0001FF3B, 0x00022E08,
        0x000219B5, 0x000238D4, 0x00024654, 0x0002109B,
        0x0001517A, 0x0001B4AA, 0x0001FDCD, 0x00029EA4,
        0x0002B4E6, 0x0002BF27, 0x00023A90, 0x0002B2E3,
        0x0001631D, 0x0001C4C3, 0x00023B9E, 0x0002A044,
        0x00012158, 0x0001DDF6, 0x00024921, 0x000263D6,
        0x000173ED, 0x0000FB05, 0x0001FC15, 0x00027D46,
        0x0002E32C, 0x00029EAD, 0x0002A653, 0x00018B36,
    }};
    StaffTimes staffTimes = sFastStaffGhostTimes;
    System::License* license = System::getCurLicense();
    System::LeaderboardEntry* entry = license->getCourseLeaderboardEntry(0, courseId);
    if (entry->hasTime == 0) {
        return 1;
    }
    u32 staffTime = staffTimes.times[courseId];
    u32 playerTime = (entry->minutes * 60 + entry->seconds) * 1000 + entry->millis;
    int result = 1;
    if (playerTime <= staffTime) {
        result = 2;
    }
    return result;
}
