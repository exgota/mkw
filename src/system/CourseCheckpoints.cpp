#pragma explicit_zero_data on
extern "C" {
extern const unsigned char lbl_1_rodata_1A8[8] __attribute__((aligned(8))) = {0x52, 0x4B, 0x43, 0x54, 0x00, 0x00, 0x00, 0x00};
}
#pragma explicit_zero_data reset

#define VEC2_DTOR_INLINE
#include "CourseCheckpoints.hpp"

#include "CourseMap.hpp"
#include "host_system/SystemManager.hpp"

// Checkpoint sector search & distance logic adapted from Kinoko (MIT license,
// Copyright (c) Kinoko contributors, game/system/map/MapdataCheckPoint.cc and
// game/system/CourseMap.cc).

namespace System {

bool MapdataCheckPoint::checkSector(const LinkedCheckpoint& next,
                                    const EGG::Vector2f& p0,
                                    const EGG::Vector2f& p1) const {
  if (-(next.p0diff.y) * p0.x + next.p0diff.x * p0.y < 0.0f)
    return false;

  if (next.p1diff.y * p1.x - next.p1diff.x * p1.y < 0.0f)
    return false;

  return true;
}

static inline f32 dot2(const EGG::Vector2f& a, const EGG::Vector2f& b) {
  return a.x * b.x + a.y * b.y;
}

bool MapdataCheckPoint::checkDistanceRatio(const LinkedCheckpoint& next,
                                           const EGG::Vector2f& p0,
                                           const EGG::Vector2f& p1,
                                           f32* distanceRatio) const {
  f32 d1 = dot2(mDir, p1);
  f32 d2 = -dot2(next.checkpoint->mDir, p0);
  *distanceRatio = d1 / (d1 + d2);
  return *distanceRatio >= 0.0f && *distanceRatio <= 1.0f;
}

MapdataCheckPoint::Completion MapdataCheckPoint::checkSectorAndDistanceRatio_(
    const LinkedCheckpoint& next, const EGG::Vector2f& p0,
    const EGG::Vector2f& p1, f32* distanceRatio) const {
  if (!checkSector(next, p0, p1)) {
    return Completion_1;
  }

  return checkDistanceRatio(next, p0, p1, distanceRatio) ? Completion_0
                                                         : Completion_2;
}

MapdataCheckPoint::Completion MapdataCheckPoint::checkSectorAndDistanceRatio(
    const EGG::Vector3f& pos, f32* distanceRatio) const {
  f32 ry = mpData->right.y;
  f32 rx = mpData->right.x;
  EGG::Vector2f p1;
  p1.y = pos.z - ry;
  p1.x = pos.x - rx;
  bool betweenSides = false;

  for (s32 i = 0; i < mNextCount; i++) {
    f32 ly = mNextPoints[i].checkpoint->mpData->left.y;
    f32 lx = mNextPoints[i].checkpoint->mpData->left.x;
    EGG::Vector2f p0;
    p0.y = pos.z - ly;
    p0.x = pos.x - lx;
    switch (checkSectorAndDistanceRatio_(mNextPoints[i], p0, p1,
                                         distanceRatio)) {
    case Completion_0:
      return Completion_0;
    case Completion_2:
      betweenSides = true;
      break;
    }
  }

  return betweenSides ? Completion_2 : Completion_1;
}

} // namespace System

namespace EGG {
Vector2f::~Vector2f() {}
} // namespace EGG

namespace System {

s16 CourseMap::searchNextCheckpoint(s32 playerIdx, const EGG::Vector3f& pos,
                                    s16 depth, const MapdataCheckPoint* cp,
                                    f32* distanceRatio, u32 flags,
                                    bool useCache) const {
  s16 id = -1;
  s16 nextDepth = depth >= 0 ? depth + 1 : -1;
  for (u16 i = 0; i < cp->nextCount(); i++) {
    MapdataCheckPoint* next = cp->nextPoint(i);
    if (!useCache || !next->isPlayerFlagged(playerIdx)) {
      id = findSectorRec(playerIdx, pos, nextDepth, false, next, distanceRatio,
                         flags);
      if (id != -1) {
        break;
      }
    }
  }
  return id;
}

s16 CourseMap::searchPrevCheckpoint(s32 playerIdx, const EGG::Vector3f& pos,
                                    s16 depth, const MapdataCheckPoint* cp,
                                    f32* distanceRatio, u32 flags,
                                    bool useCache) const {
  s16 id = -1;
  s16 nextDepth = depth >= 0 ? depth + 1 : -1;
  for (u16 i = 0; i < cp->prevCount(); i++) {
    MapdataCheckPoint* prev = cp->prevPoint(i);
    if (!useCache || !prev->isPlayerFlagged(playerIdx)) {
      id = findSectorRec(playerIdx, pos, nextDepth, true, prev, distanceRatio,
                         flags);
      if (id != -1) {
        break;
      }
    }
  }
  return id;
}

s16 CourseMap::findSectorRec(s32 playerIdx, const EGG::Vector3f& pos, s16 depth,
                             bool isBackwards, MapdataCheckPoint* cp,
                             f32* distanceRatio, u32 flags) const {
  s32 maxDepth = (flags & 4) ? 12 : 6;
  if (depth >= 0 && depth > maxDepth) {
    return -1;
  }

  bool flagged = cp->isPlayerFlagged(playerIdx);
  MapdataCheckPoint::Completion res = MapdataCheckPoint::Completion_1;
  if (!flagged) {
    res = cp->checkSectorAndDistanceRatio(pos, distanceRatio);
  }
  cp->setPlayerFlags(playerIdx);

  if (res == MapdataCheckPoint::Completion_0) {
    return cp->id();
  }

  if (!isBackwards) {
    if ((flags & 1) && res == MapdataCheckPoint::Completion_2 &&
        *distanceRatio < 0.0f) {
      *distanceRatio = 0.0f;
      return cp->id();
    }

    if (!(flags & 2) && static_cast<s8>(cp->data()->lapCheck) >= 0) {
      return -1;
    }

    if (res == MapdataCheckPoint::Completion_2 && *distanceRatio > 1.0f) {
      flags |= 1;
    } else {
      flags &= ~1;
    }

    s16 id = searchNextCheckpoint(playerIdx, pos, depth, cp, distanceRatio,
                                  flags, false);
    if (id == -1) {
      id = searchPrevCheckpoint(playerIdx, pos, depth, cp, distanceRatio, flags,
                                true);
    }
    return id;
  } else {
    if ((flags & 1) && res == MapdataCheckPoint::Completion_2 &&
        *distanceRatio > 1.0f) {
      *distanceRatio = 1.0f;
      return cp->id();
    }

    if (!(flags & 2) && static_cast<s8>(cp->data()->lapCheck) >= 0) {
      return -1;
    }

    if (res == MapdataCheckPoint::Completion_2 && *distanceRatio < 0.0f) {
      flags |= 1;
    } else {
      flags &= ~1;
    }

    s16 id = searchPrevCheckpoint(playerIdx, pos, depth, cp, distanceRatio,
                                  flags, false);
    if (id == -1) {
      id = searchNextCheckpoint(playerIdx, pos, depth, cp, distanceRatio, flags,
                                true);
    }
    return id;
  }
}

// Keep the outer checkpoint live across the recursive search of its neighbors.
static inline MapdataCheckPoint* linkedPoint(MapdataCheckPoint* point) {
  return point;
}

s16 CourseMap::findSector(s32 playerIdx, const EGG::Vector3f& pos, u16 cpId,
                          f32* distanceRatio, bool fullSearch) const {
  clearSectorChecked();

  MapdataCheckPoint* cp = getCheckPoint(cpId);
  s16 id = -1;
  MapdataCheckPoint::Completion res =
      cp->checkSectorAndDistanceRatio(pos, distanceRatio);
  cp->setPlayerFlags(playerIdx);

  u32 flags = 0;
  if (fullSearch) {
    flags = 6;
  }

  switch (res) {
  case MapdataCheckPoint::Completion_0:
    id = cp->id();
    break;

  case MapdataCheckPoint::Completion_2:
    if (*distanceRatio > 0.5f) {
      for (s32 i = 0; i < cp->nextCount(); i++) {
        id = findSectorRec(playerIdx, pos, 1, false, cp->nextPoint(i),
                           distanceRatio, flags);
        if (id != -1) {
          break;
        }
      }

      if (id == -1) {
        for (s32 i = 0; i < cp->nextCount(); i++) {
          MapdataCheckPoint* next = linkedPoint(cp->nextPoint(i));
          for (s32 j = 0; j < next->prevCount(); j++) {
            MapdataCheckPoint* prev = next->prevPoint(j);
            if (prev != cp) {
              id = findSectorRec(playerIdx, pos, 1, true, prev, distanceRatio,
                                 flags);
              if (id != -1) {
                break;
              }
            }
          }
        }

        if (id == -1) {
          for (s32 i = 0; i < cp->prevCount(); i++) {
            MapdataCheckPoint* prev = linkedPoint(cp->prevPoint(i));
            for (s32 j = 0; j < prev->nextCount(); j++) {
              MapdataCheckPoint* next = prev->nextPoint(j);
              if (next != cp) {
                id = findSectorRec(playerIdx, pos, 1, false, next,
                                   distanceRatio, flags);
                if (id != -1) {
                  break;
                }
              }
            }
          }
        }
      }

      if (id == -1) {
        for (s32 i = 0; i < cp->prevCount(); i++) {
          id = findSectorRec(playerIdx, pos, 1, true, cp->prevPoint(i),
                             distanceRatio, flags);
          if (id != -1) {
            break;
          }
        }
      }
    } else {
      for (s32 i = 0; i < cp->prevCount(); i++) {
        id = findSectorRec(playerIdx, pos, 1, true, cp->prevPoint(i),
                           distanceRatio, flags);
        if (id != -1) {
          break;
        }
      }

      if (id == -1) {
        for (s32 i = 0; i < cp->prevCount(); i++) {
          MapdataCheckPoint* prev = linkedPoint(cp->prevPoint(i));
          for (s32 j = 0; j < prev->nextCount(); j++) {
            MapdataCheckPoint* next = prev->nextPoint(j);
            if (next != cp) {
              id = findSectorRec(playerIdx, pos, 1, false, next, distanceRatio,
                                 flags);
              if (id != -1) {
                break;
              }
            }
          }
        }

        if (id == -1) {
          for (s32 i = 0; i < cp->nextCount(); i++) {
            MapdataCheckPoint* next = linkedPoint(cp->nextPoint(i));
            for (s32 j = 0; j < next->prevCount(); j++) {
              MapdataCheckPoint* prev = next->prevPoint(j);
              if (prev != cp) {
                id = findSectorRec(playerIdx, pos, 1, true, prev, distanceRatio,
                                   flags);
                if (id != -1) {
                  break;
                }
              }
            }
          }
        }
      }

      if (id == -1) {
        for (s32 i = 0; i < cp->nextCount(); i++) {
          id = findSectorRec(playerIdx, pos, 1, false, cp->nextPoint(i),
                             distanceRatio, flags);
          if (id != -1) {
            break;
          }
        }
      }
    }
    break;

  case MapdataCheckPoint::Completion_1:
    for (s32 i = 0; i < cp->nextCount(); i++) {
      MapdataCheckPoint* next = linkedPoint(cp->nextPoint(i));
      for (s32 j = 0; j < next->prevCount(); j++) {
        MapdataCheckPoint* prev = next->prevPoint(j);
        if (prev != cp) {
          id = findSectorRec(playerIdx, pos, 1, true, prev, distanceRatio,
                             flags);
          if (id != -1) {
            break;
          }
        }
      }
    }

    if (id == -1) {
      for (s32 i = 0; i < cp->prevCount(); i++) {
        MapdataCheckPoint* prev = linkedPoint(cp->prevPoint(i));
        for (s32 j = 0; j < prev->nextCount(); j++) {
          MapdataCheckPoint* next = prev->nextPoint(j);
          if (next != cp) {
            id = findSectorRec(playerIdx, pos, 1, false, next, distanceRatio,
                               flags);
            if (id != -1) {
              break;
            }
          }
        }
      }
    }

    if (id == -1) {
      for (s32 i = 0; i < cp->nextCount(); i++) {
        id = findSectorRec(playerIdx, pos, 1, false, cp->nextPoint(i),
                           distanceRatio, flags);
        if (id != -1) {
          break;
        }
      }
    }

    if (id == -1) {
      for (s32 i = 0; i < cp->prevCount(); i++) {
        id = findSectorRec(playerIdx, pos, 1, true, cp->prevPoint(i),
                           distanceRatio, flags);
        if (id != -1) {
          break;
        }
      }
    }
    break;
  }

  if (id == -1) {
    for (s32 i = 0; i < cp->nextCount(); i++) {
      id = findSectorRec(playerIdx, pos, -1, false, cp->nextPoint(i),
                         distanceRatio, 0);
      if (id != -1) {
        break;
      }
    }

    if (id == -1) {
      for (s32 i = 0; i < cp->prevCount(); i++) {
        id = findSectorRec(playerIdx, pos, -1, true, cp->prevPoint(i),
                           distanceRatio, 0);
        if (id != -1) {
          break;
        }
      }
    }
  }

  if (fullSearch && id == -1) {
    for (u16 i = 0; i < getCheckPointCount(); i++) {
      MapdataCheckPoint* p = getCheckPoint(i);
      if (!p->isPlayerFlagged(playerIdx)) {
        MapdataCheckPoint::Completion c =
            p->checkSectorAndDistanceRatio(pos, distanceRatio);
        p->setPlayerFlags(playerIdx);
        if (c == MapdataCheckPoint::Completion_0) {
          id = i;
          break;
        }
      }
    }
  }

  return id;
}

void CourseMap::clearSectorChecked() const {
  for (u16 i = 0; i < getCheckPointCount(); i++) {
    getCheckPoint(i)->resetFlags();
  }
}

u16 CourseMap::getEntryOffsetMs(u16 cpId, const EGG::Vector3f& pos,
                                const EGG::Vector3f& prevPos) const {
  EGG::Vector2f p2(prevPos.x, prevPos.z);
  EGG::Vector2f p1(pos.x, pos.z);
  return getCheckPoint(cpId)->getEntryOffsetMs(p2, p1);
}

static inline f32 getFrameSize60() {
  return SystemManager::sInstance->mFrameSize60;
}

u16 MapdataCheckPoint::getEntryOffsetMs(const EGG::Vector2f& prevPos,
                                        const EGG::Vector2f& pos) const {
  EGG::Vector2f vel = pos - prevPos;
  f32 refresh = SystemManager::sInstance->mFrameSize60;
  f32 invRefresh = 1.0f / refresh;
  vel.x *= invRefresh;
  vel.y *= invRefresh;

  EGG::Vector2f disp = (prevPos - mMidpoint) + vel;
  u16 k = 1;
  for (; k < getFrameSize60(); k++) {
    if (disp.x * mDir.x + disp.y * mDir.y >= 0.0f) {
      break;
    }
    disp = disp + vel;
  }
  return k;
}

} // namespace System

namespace EGG {
#pragma push
#pragma inline_max_auto_size(0)
Vector2f Vector2f::operator-(const Vector2f& rhs) const {
  return Vector2f(x - rhs.x, y - rhs.y);
}
Vector2f Vector2f::operator+(const Vector2f& rhs) const {
  return Vector2f(x + rhs.x, y + rhs.y);
}
#pragma pop
} // namespace EGG

namespace System {

static inline MapdataCheckPoint*
getCheckPointIfValid(const MapdataCheckPointAccessor* self, u16 i) {
  if (i < self->numEntries) {
    return self->entries[i];
  }
  return nullptr;
}

f32 MapdataCheckPointAccessor::computeMeanDistanceFrom(u16 cpId) const {
  f32 total = 0.0f;
  MapdataCheckPoint* cp = getCheckPointIfValid(this, cpId);
  for (u16 i = 0; i < cp->nextCount(); i++) {
    total += cp->nextDistance(i);
    if (mFinishLineId != cp->nextPoint(i)->id()) {
      total += computeMeanDistanceFrom(cp->nextPoint(i)->id());
    }
  }
  total /= cp->nextCount();
  return total;
}

f32 MapdataCheckPointAccessor::computeMeanTotalDistance() const {
  if (numEntries != 0) {
    return computeMeanDistanceFrom(mFinishLineId);
  }
  return 0.0f;
}

} // namespace System
