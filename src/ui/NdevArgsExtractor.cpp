// Reads the arguments that a development console passes to the game.
// Class name from Pulsar (MIT, Copyright (c) 2023 MelgMKW).

#include <ui/NdevArgsExtractor.hpp>

#include <host_system/SystemManager.hpp>
#include <stdio.h>
#include <string.h>
#include <system/InitScene.hpp>
#include <system/MiiManager.hpp>
#include <system/SaveDataManager.hpp>
#include <ui/section/SectionMgr.hpp>

namespace UI {

extern "C" void SectionPad_setID(SectionPad* self, s32 player, s32 id);

//! The start of an argument: "-", its letter and the terminator.
struct Key {
  char text[3];
};

static inline const RFLCreateID* getCurrentCreateId() {
  return reinterpret_cast<const RFLCreateID*>(
      &System::SaveDataManager::spInstance->getCurrentLicense()->miiId());
}

//! Whether the Mii of the current license still exists.
static inline bool hasMii(const RFLCreateID* id) {
  System::Mii* mii = System::MiiManager::spInstance->create(
      id, System::InitScene::spInstance->mHeapCollection.mpHeaps[HeapCollection::HEAP_ID_MEM2]);
  bool exists = mii != nullptr && mii->mIsLoaded;
  delete mii;
  return exists;
}

static inline void updateDate() {
  const System::Date& oldDate = System::SaveDataManager::spInstance->getCurrentLicense()->date();
  const System::Date& date =
      reinterpret_cast<const System::Date&>(System::SystemManager::sInstance->mDate);
  if (oldDate.getYear() != date.getYear() || oldDate.getMonth() != date.getMonth() ||
      oldDate.getDay() != date.getDay()) {
    System::SaveDataManager::spInstance->getCurrentLicense()->changeDate(date);
    System::SaveDataManager::spInstance->getCurrentLicense()->shiftUnk93ea();
  }
}

NdevArgsExtractor::NdevArgsExtractor() {}

NdevArgsExtractor::~NdevArgsExtractor() {}

SectionId NdevArgsExtractor::extractAllArgs() {
  if (System::SystemManager::sInstance->pNdevArgument == nullptr) {
    return SECTION_NONE;
  }

  SectionPad_setID(&SectionMgr::sInstance->pad, 0, extractPad());

  SectionId section = extractSection();
  switch (section) {
  case SECTION_MAIN_MENU_FROM_BOOT:
    return section;
  case SECTION_MII_SELECT_1: {
    s32 license = extractLicense();
    if (license >= 0 && !System::SaveDataManager::spInstance->hasLicense(license)) {
      SectionMgr::sInstance->mSectionParams->mLicenseNum = license;
      return section;
    }
    break;
  }
  case SECTION_MII_SELECT_2: {
    s32 license = extractLicense();
    if (license >= 0 && System::SaveDataManager::spInstance->hasLicense(license)) {
      System::SaveDataManager::spInstance->selectLicense(static_cast<u8>(license));
      if (!hasMii(getCurrentCreateId())) {
        SectionMgr::sInstance->mSectionParams->mLicenseNum = license;
        updateDate();
        return section;
      }
    }
    break;
  }
  case SECTION_SINGLE_P_CHAN_RACE_GHOST:
  case SECTION_SINGLE_P_LB_RACE_GHOST:
  case SECTION_SINGLE_P_LIST_RACE_GHOST:
  case SECTION_RACE_GHOST_FROM_CHAN_BOOT:
  case SECTION_WATCH_REPLAY_FROM_CHAN_BOOT:
  case SECTION_GHOST_RACE_WITH_DATA:
  case SECTION_GHOST_RACE_WITHOUT_DATA:
  case SECTION_FRIENDS_LIST_2:
  case SECTION_TOURNAMENT_CHANGE_CHARA: {
    s32 license = extractLicense();
    if (license >= 0 && System::SaveDataManager::spInstance->hasLicense(license)) {
      System::SaveDataManager::spInstance->selectLicense(static_cast<u8>(license));
      const RFLCreateID* id = getCurrentCreateId();
      if (hasMii(id)) {
        SectionMgr::sInstance->mSectionParams->mLicenseNum = license;
        SectionMgr::sInstance->mSectionParams->mLocalPlayerMiis.loadMii(0, id);
        updateDate();
        if (!((section >= SECTION_SINGLE_P_CHAN_RACE_GHOST && section <= SECTION_SINGLE_P_LIST_RACE_GHOST) ||
              (section >= SECTION_RACE_GHOST_FROM_CHAN_BOOT && section <= SECTION_WATCH_REPLAY_FROM_CHAN_BOOT))) {
          if (section == SECTION_FRIENDS_LIST_2) {
            s32 friendIdx = extractFriendIdx();
            if (friendIdx < 0) {
              break;
            }
            SectionMgr::sInstance->mSectionParams->mFriendIdxJoinedViaChannel = friendIdx;
            return section;
          }
        } else {
          s32 ghostType = extractGhostType();
          s32 courseId = extractCourseId();
          s32 ghostLicense = extractGhostLicense();
          if (ghostType == GHOST_NONE || courseId == -1 || ghostLicense < 0 ||
              !System::SaveDataManager::spInstance->hasLicense(ghostLicense)) {
            break;
          }
          SectionMgr::sInstance->mSectionParams->mGhostType = (GhostType)ghostType;
          SectionMgr::sInstance->mSectionParams->mCourseId = (CourseId)courseId;
          SectionMgr::sInstance->mSectionParams->mLicenseId = ghostLicense;
          return section;
        }
        return section;
      }
    }
    break;
  }
  }
  return SECTION_NONE;
}

SectionId NdevArgsExtractor::extractSection() {
  s32 value;
  if (!extractInt('s', &value)) {
    return SECTION_NONE;
  }
  SectionId section = (SectionId)value;
  return Section::func_80631c10(section) == 1 ? section : SECTION_NONE;
}

s32 NdevArgsExtractor::extractLicense() {
  s32 license;
  if (!extractInt('l', &license)) {
    return -1;
  }
  if (license >= 0 && license <= 3) {
    return license;
  }
  return -1;
}

s32 NdevArgsExtractor::extractPad() {
  s32 pad;
  if (!extractInt('p', &pad)) {
    return 0;
  }
  switch (pad) {
  case 0x111:
  case 0x112:
  case 0x113:
  case 0x124:
  case 0x211:
  case 0x212:
  case 0x213:
  case 0x224:
  case 0x311:
  case 0x312:
  case 0x313:
  case 0x324:
  case 0x411:
  case 0x412:
  case 0x413:
  case 0x424:
    return pad;
  }
  return 0;
}

s32 NdevArgsExtractor::extractGhostType() {
  s32 ghostType;
  if (!extractInt('t', &ghostType)) {
    return GHOST_NONE;
  }
  s32 result = 0;
  if (ghostType >= 0 && ghostType <= 0x27) {
    result = ghostType;
  }
  return result;
}

s32 NdevArgsExtractor::extractCourseId() {
  s32 courseId;
  if (!extractInt('c', &courseId)) {
    return -1;
  }
  if (courseId >= 0 && courseId <= 0x1f) {
    return courseId;
  }
  return -1;
}

s32 NdevArgsExtractor::extractGhostLicense() {
  s32 license;
  if (!extractInt('f', &license)) {
    return -1;
  }
  if (license >= 0 && license <= 3) {
    if (System::SaveDataManager::spInstance->hasLicense(license)) {
      return license;
    }
    return -1;
  }
  return -1;
}

s32 NdevArgsExtractor::extractFriendIdx() {
  s32 friendIdx;
  extractInt('r', &friendIdx);
  if (friendIdx >= 0 && friendIdx <= 29) {
    return friendIdx;
  }
  return -1;
}

u64 NdevArgsExtractor::extractW() {
  u64 value;
  return !extractU64('w', &value) ? 0 : value;
}

u64 NdevArgsExtractor::extractD() {
  u64 value;
  if (!extractU64('d', &value)) {
    union {
      u64 value;
      u32 words[2];
    } none;
    none.words[0] = 0;
    none.words[1] = 0;
    return none.value;
  }
  return value;
}

bool NdevArgsExtractor::extractInt(char letter, s32* value) {
  const char* args = System::SystemManager::sInstance->pNdevArgument;
  if (args == nullptr) {
    return false;
  }
  static char sTemplate[4] = "-";
  Key key = *reinterpret_cast<Key*>(sTemplate);
  // volatile keeps the first store to this character, which the target has.
  static_cast<volatile char&>(key.text[1]) = letter;
  const char* arg = strstr(args, key.text);
  if (arg == nullptr) {
    return false;
  }
  if (arg == args || arg[-1] == ' ') {
    return sscanf(arg + 2, "%d", value) != -1;
  }
  return false;
}

bool NdevArgsExtractor::extractU64(char letter, u64* value) {
  const char* args = System::SystemManager::sInstance->pNdevArgument;
  if (args == nullptr) {
    return false;
  }
  static char sTemplate[4] = "-";
  Key key = *reinterpret_cast<Key*>(sTemplate);
  static_cast<volatile char&>(key.text[1]) = letter;
  const char* arg = strstr(args, key.text);
  if (arg == nullptr) {
    return false;
  }
  if (arg == args || arg[-1] == ' ') {
    s64 result = sscanf(arg + 2, "%lld", value);
    return result != -1;
  }
  return false;
}

} // namespace UI
