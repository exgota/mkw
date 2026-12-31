#pragma once

// Class adapted from Pulsar (GameSource/MarioKartWii/System/NdevArgsExtractor.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>

namespace UI {

//! Reads the arguments that a development console can pass to the game, such as "-s" for the first section, "-l" for
//! the license and "-c" for the course.
class NdevArgsExtractor {
public:
  NdevArgsExtractor(); // 805b9300
  ~NdevArgsExtractor(); // 805b9304
  //! @return The section to start with, or SECTION_NONE.
  SectionId extractAllArgs(); // 805b9344

private:
  SectionId extractSection(); // 805ba08c
  s32 extractLicense(); // 805ba184
  s32 extractPad(); // 805ba274
  s32 extractGhostType(); // 805ba3d8
  s32 extractCourseId(); // 805ba4c8
  s32 extractGhostLicense(); // 805ba5b8
  s32 extractFriendIdx(); // 805ba6e0
  u64 extractW(); // 805ba798
  u64 extractD(); // 805ba88c
  //! Reads the number that follows "-" and the letter.
  bool extractInt(char letter, s32* value); // 805ba98c
  bool extractU64(char letter, u64* value); // 805baa60
};

} // namespace UI
