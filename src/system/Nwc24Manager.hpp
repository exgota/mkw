#pragma once

#include <rk_types.h>

#include <system/Competition.hpp>

extern "C" {
bool fn_1_15BA00(void* nwc24Manager);
bool fn_1_164164(void* nwc24Manager, u8* result);
bool fn_1_15BA28(void* nwc24Manager, u32* competitionId);
s32 ServerMgr_getServerState(const void* nwc24Manager);
s32 ServerMgr_getState(const void* nwc24Manager);
s32 fn_1_158C00(const void* nwc24Manager);
u32 fn_1_158C1C(const void* nwc24Manager);
u32 ServerMgr_getError(void* nwc24Manager);
bool fn_1_1611D4(void* nwc24Manager);
void fn_1_16368C(void* nwc24Manager);
bool fn_1_15D9E0(void* nwc24Manager, const u64* friendCode, const void* rawGhost);
s32 fn_1_1664AC(const void* nwc24Manager);
bool fn_1_158D44(const void* nwc24Manager);
void ServerMgr_update(void* nwc24Manager);
void fn_1_15C798(void* nwc24Manager);
void fn_1_15B064(void* nwc24Manager);
bool ServerMgr_checkNWC24Available(const void* nwc24Manager);
bool ServerMgr_hasCourseNewFriendRecord(void* nwc24Manager, s32 courseId);
bool ServerMgr_countFriendsToInviteViaMsgBoard(void* nwc24Manager);
s32 fn_1_1665BC(const void* nwc24Manager);
bool getCompetitionWrapper(void* nwc24Manager, System::CompetitionWrapper* competition);
}

namespace System {

//! Runs the downloads and uploads of the Mario Kart Channel and the competitions, one job at a
//! time. The class itself is not decompiled yet, so its functions still have their address names.
class Nwc24Manager {
public:
  enum JobState {
    JOB_STATE_RUNNING = 1,
  };

  enum JobResult {
    JOB_RESULT_SUCCESS = 1,
    JOB_RESULT_NOT_FOUND = 3,
    JOB_RESULT_FAILED = 6,
  };

  enum Failure {
    FAILURE_SYSTEM_MEMORY = 7,
  };

  //! Whether a competition was found whose result is still open.
  bool hasOpenCompetition() { return fn_1_15BA00(this); }
  //! Asks the server about the open competition. Returns false if the job could not start.
  bool requestCompetition(u8* result) { return fn_1_164164(this, result); }
  bool findNextCompetition(u32* competitionId) { return fn_1_15BA28(this, competitionId); }
  bool getCompetition(CompetitionWrapper* competition) {
    return getCompetitionWrapper(this, competition);
  }

  s32 getFirstCompetition() const { return fn_1_1665BC(this); }

  //! Whether the rankings and competitions have to be downloaded again.
  bool isDataOutdated() const { return ServerMgr_checkNWC24Available(this); }
  //! Whether a friend set a new record on the course.
  bool hasNewRecord(s32 courseId) { return ServerMgr_hasCourseNewFriendRecord(this, courseId); }
  bool canInviteFriends() { return ServerMgr_countFriendsToInviteViaMsgBoard(this); }

  bool isReady() const { return fn_1_158D44(this); }
  void startInit() { fn_1_15C798(this); }
  //! Deletes the downloads that the console does in the background for this game.
  void startDeletingDownloads() { fn_1_1611D4(this); }
  void cancel() { fn_1_16368C(this); }
  //! Ends the running job. It is over once the state is no longer JOB_STATE_RUNNING.
  void stopJob() { fn_1_15B064(this); }
  void update() { ServerMgr_update(this); }

  s32 getJobState() const { return ServerMgr_getServerState(this); }
  s32 getJobResult() const { return ServerMgr_getState(this); }
  //! Why the job failed, if its result is JOB_RESULT_FAILED.
  s32 getFailure() { return ServerMgr_getError(this); }
  u32 getErrorCode() const { return fn_1_158C1C(this); }
  //! The error code without its sign, as the messages show it.
  s32 getShownErrorCode() const { return fn_1_158C00(this); }

  //! Sends a ghost to a friend. Returns false if the job could not start.
  bool sendGhost(const u64* friendCode, const void* rawGhost) {
    return fn_1_15D9E0(this, friendCode, rawGhost);
  }
  //! How many ghosts were sent since the last limit reset. The limit is five.
  s32 getSentGhostCount() const { return fn_1_1664AC(this); }
};

extern Nwc24Manager* ptr_Nwc24Manager;

} // namespace System
