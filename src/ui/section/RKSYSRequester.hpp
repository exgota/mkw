#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Section/RKSYSRequester.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>

namespace UI {

//! In the order in which open requests are handled.
enum RequestType {
  REQUEST_NONE = -1,
  REQUEST_ERASE_RKSYS = 0,
  REQUEST_SAVE_GHOST = 1,
  REQUEST_SAVE_LICENSE = 2,
  REQUEST_ERASE_GHOST = 3,
  REQUEST_GET_GHOST = 4,
  REQUEST_GET_ALL_GHOSTS = 5,
  REQUEST_COUNT = 6
};

//! Results of the SaveDataManager.
enum SaveError {
  SAVE_ERROR_NONE = 0,
  SAVE_ERROR_CORRUPT = 3,
  SAVE_ERROR_NO_FILE = 4,
  SAVE_ERROR_SYSTEM_MEMORY = 6,
  SAVE_ERROR_NAND = 7,
  SAVE_ERROR_COUNTRY_CHANGED = 9,
};

//! Passes the work on the save file to the SaveDataManager, one request at a time, and shows the
//! error screens if something goes wrong. A second request of the same type replaces the first.
class RKSYSRequester {
public:
  enum { CURRENT_LICENSE = -1 };

  enum NandError {
    NAND_ERROR_NO_FREE_INODES = 0x2,
    NAND_ERROR_NO_FREE_BLOCKS = 0x4,
  };

  RKSYSRequester();  // 806209e8
  ~RKSYSRequester(); // 80620a8c

  void reset();  // 80620b04
  void update(); // 80620b40
  //! @return The section for the state of the save file, or SECTION_NONE if there is no problem.
  SectionId init();
  void close();             // 80620da4, after the player chose to go on without saving
  void handleRequest();     // 80620dd8
  void handleAllRequests(); // 806211dc, blocks until everything is done
  bool checkRequests();     // 806212fc
  bool hasError();          // 806213a4
  void showMemoryError();   // 806213b8
  bool hasMemoryError() const { return mError == SAVE_ERROR_SYSTEM_MEMORY; }
  u32 getNandError() const { return mNandError; }
  bool isDisabled() const { return mIsDisabled; }
  //! Every request is ignored from then on.
  void disable() {
    mIsDisabled = true;
    close();
  }

  void requestEraseAllGhosts();          // 806213cc
  void requestSaveLicense();             // 806213e4
  void notifyNewLicenseContent();        // 80621410
  void requestSaveLicenseIfNewContent(); // 80621434

  void requestSaveGhost(GhostGroupType type, u8 ghostIndex, const GhostData* data); // 80621484
  void requestSaveGhostToLicense(u8 licenseId, GhostGroupType type, u8 ghostIndex,
                                 const GhostData* data); // 8062182c
  void requestEraseGhost(GhostGroupType type, u8 ghostIndex, CourseId courseId); // 80621bd0
  void requestEraseGhostFromLicense(u8 licenseId, GhostGroupType type, u8 ghostIndex,
                                    CourseId courseId); // 80621c08
  void requestGetDLdGhost(GhostGroupType type, u8 ghostIndex, CourseId courseId,
                          bool checkValidity); // 80621c3c
  void requestGetGhostFromLicense(u8 licenseId, GhostGroupType type, u8 ghostIndex,
                                  CourseId courseId, bool checkValidity); // 80621c78
  void requestGetGroupGhosts(GhostGroup* group);                          // 80621cb0
  void requestGetGroupGhostsFromLicense(u8 licenseId, GhostGroup* group); // 80621ce0

private:
  struct SaveGhostParams {
    s32 mLicenseId;       // 0x0, or CURRENT_LICENSE
    GhostGroupType mType; // 0x4
    u8 mIndex;            // 0x8
    GhostData mData;      // 0xc
  };

  struct GhostParams {
    void set(s32 licenseId, GhostGroupType type, u8 index, CourseId courseId) {
      mLicenseId = licenseId;
      mType = type;
      mIndex = index;
      mCourseId = courseId;
    }

    s32 mLicenseId;       // 0x0, or CURRENT_LICENSE
    GhostGroupType mType; // 0x4
    u8 mIndex;            // 0x8
    CourseId mCourseId;   // 0xc
  };

  void clearRequests();
  void updateError();

  bool mHasRequest[REQUEST_COUNT]; // 0x0
  RequestType mCurRequest;         // 0x8
  s32 mError;                      // 0xc
  u32 mNandError;                  // 0x10, flags of NandError
  bool mIsDisabled;                // 0x14
  bool mShouldShowError;           // 0x15
  bool mLicenseHasNewContent;      // 0x16
  SaveGhostParams mSaveGhost;      // 0x18
  GhostParams mGetGhost;           // 0xfc
  bool mCheckValidity;             // 0x10c
  GhostParams mEraseGhost;         // 0x110
  s32 mGroupLicenseId;             // 0x120, or CURRENT_LICENSE
  GhostGroup* mGroup;              // 0x124
};
static_assert(sizeof(RKSYSRequester) == 0x128);

} // namespace UI
