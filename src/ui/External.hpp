#pragma once

// Types from other parts of the game that the UI embeds or points to.
// Class layouts adapted from Pulsar (GameSource). MIT License,
// Copyright (c) 2023 MelgMKW

#include <rk_types.h>

#include <egg/core/eggHeap.hpp>
#include <egg/core/eggTaskThread.hpp>
#include <egg/core/eggUnitHeap.hpp>
#include <egg/math/eggVector.hpp>

#include <nw4r/ut/ut_LinkList.hpp>

#include <system/GhostFile.hpp>

struct GXColorS10 {
  s16 r;
  s16 g;
  s16 b;
  s16 a;
};

namespace EGG {

class AJPGCreator;
class Effect;

struct Link {
  Link();
  Link* mNext;
  Link* mPrev;
};

class List {
public:
  List();
  virtual ~List();
  void add(Link* link);
  void* getFirst();

  Link* mPrev;
  Link* mNext;
};
static_assert(sizeof(List) == 0xc);

} // namespace EGG

namespace RFL {

struct CreateID {
  u8 data[8];
};

struct StoreData {
  u8 data[0x4c];
};

typedef int IDX;

} // namespace RFL

namespace THP {

struct VideoInfo {
  u32 xSize;
  u32 ySize;
  u32 videoType;
};

} // namespace THP

namespace System {

class Friend;
class KPadPlayer;
class RaceConfig;
class Mii;
class RKG;

} // namespace System

namespace UI {

using System::Friend;
using System::Mii;

enum SceneId {
  SCENE_ID_FS_BOOTUP = 0,
  SCENE_ID_MENU = 1,
  SCENE_ID_RACE = 2,
  SCENE_ID_RACE2 = 3,
  SCENE_ID_GLOBE = 4,
};

enum GhostGroupType {
  GROUP_SAVED,
  GROUP_DOWNLOADED,
  GROUP_EASY_STAFF,
  GROUP_EXPERT_STAFF,
  GROUP_GHOST_RACE,
  GROUP_COMPETITION,
  GROUP_NONE = 0xFF
};

enum GhostType {
  GHOST_NONE = 0x0,
  GHOST_BEST_TIME = 0x1,
  GHOST_WORLD_RECORD = 0x2,
  GHOST_CONTINENTAL_RECORD = 0x3,
  GHOST_FLAG = 0x4,
  GHOST_SPECIAL = 0x5,
  GHOST_RACE = 0x6,
  GHOST_FRIEND_FIRST = 0x7,
  GHOST_FRIEND = 0x24,
  GHOST_EASY_STAFF = 0x25,
  GHOST_EXPERT_STAFF = 0x26
};

enum BackModelType {
  BACKMODEL_STOPWATCH,
  BACKMODEL_TROPHY,
  BACKMODEL_FLAG,
  BACKMODEL_BALLOON
};

typedef System::Time Timer;
typedef System::GhostFile GhostData;
typedef System::GhostFileGroup GhostGroup;
typedef System::RawGhostFile RKG;

} // namespace UI
