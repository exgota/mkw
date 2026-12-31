typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef int s32;
typedef short s16;
typedef long long s64;

struct CalendarTime {
  s32 sec, min, hour, mday, mon, year, wday, yday, msec, usec;
};

struct PackedDate {
  u16 year : 7;
  u16 month : 4;
  u16 day : 5;
};

struct RawSave {
  u8 pad[0x26b08];
  PackedDate date;
};

struct SaveDataManager {
  u8 pad[0x24ffc];
  RawSave* raw;
};

struct Pair { u16 a, b; };
struct Group { Pair pairs[5]; };

struct GdbArg {
  u8 pad[0x1c];
  u32 id;
  u8 pad2[0x1c];
};

struct GdbPost {
  void* post;
  int req;
};

struct GdbMgr {
  s32 state;
  u32 result;
  u32 unk08;
  bool unk0C;
  u8 pad0D[3];
  u32 unk10;
  u32 pad14;
  GdbPost post;
  u8 pad20[0x98 - 0x20];
  u32 unk98;
  u32 pad9C;
  u64 startTime;
  u8 unkA8;
};

extern "C" {
extern const u32 lbl_1_rodata_B280[];
extern u8* spInstance__Q26System15SaveDataManager;
extern char lbl_1_rodata_B4B0[];
void* memset(void*, int, u32);
int snprintf(char*, u32, const char*, ...);
void B64Encode(const void*, char*, u32, u32);
void DWC_GHTTPNewPost(void*);
int ghttpPostAddFileFromMemoryA(void*, const char*, const void*, u32, const char*, void*);
int DWC_PostGHTTPData(const char*, void*, void*, void*);
void fn_1_167934();
void fn_1_1680F0(void*, u32, u32);
void fn_1_1681D8(void*);
void DWC_GdbProcess();
int DWC_GdbGetState();
void gsCoreThink(int);
void DWC_ProcessGHTTP();
u64 OSGetTime();
void OSTicksToCalendarTime(u64, CalendarTime*);
void DWC_GdbShutdown(void*);
u64 DWCi_Np_GetTimeInSeconds();
void DWC_GdbInitialize(u32, void*, u8);
void fn_1_168FCC(const char*);
int RFLSearchOfficialData(const void*, u16*);
void RFLGetStoreData(void*, int, u16);
int RFL_searchDefaultData(const void*, u16*);
}

// fn_1_1664AC

// fn_1_1664B8

static inline void setDate(int y, int m, int day, PackedDate* d) {
  d->year = y;
  d->month = m;
  d->day = day;
}

// fn_1_166550

// fn_1_1665BC

// fn_1_1665C8

namespace System {
class Time {
public:
  Time() : mIsValid(false) { mMinutes = 0; mSeconds = 0; mMilliseconds = 0; }
  Time(u16 minutes, u8 seconds, u16 milliseconds, bool isValid) {
    set2(minutes, seconds, milliseconds, isValid);
  }
  virtual ~Time() { u8 i; }
  void set2(u16 minutes, u8 seconds, u16 milliseconds, bool isValid) {
    mMinutes = minutes; mSeconds = seconds; mMilliseconds = milliseconds; mIsValid = isValid;
  }
  u16 mMinutes;
  u8 mSeconds;
  u16 mMilliseconds;
  bool mIsValid;
};
}

namespace System {
struct License {
  struct LeaderboardEntry {
    LeaderboardEntry() : mTime(0, 0, 0, false) {}

    u8 mMii[0x4c];
    Time mTime;
    u32 mCharacterId;
    u32 mVehicleId;
    u32 mControllerId;
  };

  struct Unk5920 {
    Unk5920() : mTime(0, 0, 0, false) {}

    Time mTime;
    u32 m_0c;
    u32 m_10;
    u32 m_14;
    s32 m_18;
  };

  struct Unk9188 {
    Unk9188() : mTime(0, 0, 0, false) {}

    Time mTime;
    s32 m_0c;
    u32 m_10;
  };
};
} // namespace System

typedef System::License::LeaderboardEntry LeaderboardEntry;
typedef System::License::Unk5920 Unk5920;
typedef System::License::Unk9188 Unk9188;

struct LicenseData {
  u8 pad00[0x16];
  u8 miiId[8];
  u8 pad1E[0x5920 - 0x1e];
  Unk5920 m_5920[6];
  u8 pad59C8[0x9188 - 0x59c8];
  Unk9188 m_9188[10];
  u8 pad9250[0x92c8 - 0x9250];
  u16 mCompetitionCount;
  u8 pad92CA[0x9398 - 0x92ca];
  bool mUnk9398;
  bool mUnk9399;
  u8 pad939A[0x93f0 - 0x939a];

  Unk5920* getUnk5920(u8 idx) { return &m_5920[idx]; }
  const Unk9188& getUnk9188(u16 idx) const { return m_9188[idx]; }
  void setUnk9188(const Unk9188& src, u16 idx) { m_9188[idx] = src; }
  void setCompetitionCount(u32 val) {
    mCompetitionCount = val < 0xffff ? val : 0xffff;
  }
  u16 getCompetitionCount() const {
    return (mCompetitionCount >= 0xffff) ? 0xffff : mCompetitionCount;
  }
};

struct SaveMgrFull {
  u8 pad00[0x36];
  s16 curLicense;
  LicenseData licenses[4];
};

struct ServerMgr65DC {
  u8 pad00[0x55];
  u8 unk55;
  u8 pad56[2];
  s32 unk58;
  u8 pad5C[0x41f4 - 0x5c];
  s32 unk41F4;
  u8 pad41F8[0x8b00 - 0x41f8];
  s32 unk8B00;
};

static inline int getCompMode(ServerMgr65DC* self) {
  if (self->unk41F4 == 2 && self->unk8B00 <= self->unk58) {
    switch (self->unk55) {
      case 1: return 1;
      case 2: return 2;
    }
  }
  return 3;
}

static inline LicenseData* getCurLicense65DC() {
  SaveMgrFull* mgr = (SaveMgrFull*)spInstance__Q26System15SaveDataManager;
  s16 idx = mgr->curLicense;
  return (idx >= 0) ? &mgr->licenses[(u8)idx] : 0;
}

static inline void getFirstCompRec(ServerMgr65DC* self, LeaderboardEntry* out) {
  LicenseData* lic = getCurLicense65DC();
  if (getCompMode(self) != 3) {
    bool valid = (lic->m_5920[0].m_18 == self->unk58 && lic->m_5920[0].mTime.mIsValid);
    if (valid) {
      out->mTime = lic->m_5920[0].mTime;
      out->mCharacterId = lic->m_5920[0].m_0c;
      out->mVehicleId = lic->m_5920[0].m_10;
      out->mControllerId = lic->m_5920[0].m_14;
      SaveMgrFull* mgr = (SaveMgrFull*)spInstance__Q26System15SaveDataManager;
      u8* miiId = mgr->licenses[(u8)mgr->curLicense].miiId;
      u16 idx;
      if (RFLSearchOfficialData(miiId, &idx)) {
        RFLGetStoreData(out->mMii, 0, idx);
      } else if (RFL_searchDefaultData(miiId, &idx)) {
        RFLGetStoreData(out->mMii, 6, idx);
      }
      return;
    }
    out->mTime.mIsValid = false;
    return;
  }
  out->mTime.mIsValid = false;
}

// fn_1_1665DC
extern "C" void fn_1_1665DC(ServerMgr65DC* self, const LeaderboardEntry* rec, s32 rank) {
  if (getCompMode(self) == 3) return;
  LicenseData* lic = getCurLicense65DC();
  if (rank == 0) {
    LeaderboardEntry prev;
    getFirstCompRec(self, &prev);
    if (!prev.mTime.mIsValid) {
      lic->setCompetitionCount(lic->getCompetitionCount() + 1);
    }
  }
  Unk5920 entry;
  entry.mTime = rec->mTime;
  entry.m_0c = rec->mCharacterId;
  entry.m_10 = rec->mVehicleId;
  entry.m_14 = rec->mControllerId;
  entry.m_18 = self->unk58;
  Unk5920* comps = lic->m_5920;
  for (int i = 3; i >= rank; i--) {
    lic->m_5920[(u8)(i + 1)] = comps[i];
  }
  *lic->getUnk5920(rank) = entry;
  if (rank != 0) return;

  lic->mUnk9398 = true;
  lic->mUnk9399 = true;
  s32 slot = -1;
  for (int i = 0; i < 10; i++) {
    const Unk9188& h = lic->getUnk9188(i);
    if (h.mTime.mIsValid && self->unk58 == h.m_0c) {
      slot = i;
      break;
    }
  }
  if (slot == -1) {
    for (int i = 0; i < 10; i++) {
      const Unk9188& h = lic->getUnk9188(i);
      if (!h.mTime.mIsValid) {
        slot = i;
        break;
      }
    }
    if (slot == -1) {
      s32 bestId = 0x7fffffff;
      for (int i = 0; i < 10; i++) {
        const Unk9188& h = lic->getUnk9188(i);
        if (h.m_0c < bestId) {
          bestId = h.m_0c;
          slot = i;
        }
      }
      if (slot == -1) return;
    }
  }
  Unk9188 he;
  he.mTime = rec->mTime;
  he.m_0c = self->unk58;
  he.m_10 = rec->mControllerId;
  lic->setUnk9188(he, slot);
}

// fn_1_166E18
extern "C" bool fn_1_166E18(u8* a, u8* b) {
  bool res = false;
  if (*(s32*)(b + 0x18) == *(s32*)(a + 0x58) && b[0xa] != 0)
    res = true;
  return res;
}

// fn_1_166E44

// fn_1_166E68

// fn_1_166E74

// fn_1_166E7C

// fn_1_166E84

// fn_1_166E8C

// fn_1_166FCC

// fn_1_167014

// fn_1_167090
