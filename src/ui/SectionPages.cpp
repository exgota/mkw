// Names informed by Pulsar (MIT, Copyright (c) 2023 MelgMKW).

// The part of the section that knows which pages exist: it creates them, picks
// the ones each section needs and names their archives.

#include <ui/section/Section.hpp>

#include <ui/section/SectionMgr.hpp>

// The compiler puts the vtables of these templates in the order in which they
// are first instantiated.
namespace UI {
class PushButton;
static_assert(sizeof(PtmfHolderBase_2A<void, PushButton&, u32>) == 0x4);
static_assert(sizeof(PtmfHolderBase_2A<void, PushButton*, u32>) == 0x4);
} // namespace UI

#include <ui/page/RaceHUD/GPReplayHUD.hpp>
#include <ui/page/RaceHUD/GhostRaceHUD.hpp>
#include <ui/page/RaceHUD/TTHUD.hpp>
#include <ui/page/RaceHUD/GPHUD.hpp>
#include <ui/page/RaceHUD/VSHUD.hpp>
#include <ui/page/RaceHUD/BattleHUD.hpp>
#include <ui/page/RaceHUD/WifiVSHUD.hpp>
#include <ui/page/RaceHUD/WifiFriendVSHUD.hpp>
#include <ui/page/RaceHUD/LiveViewHUD.hpp>
#include <ui/page/RaceHUD/LiveBattleViewHUD.hpp>
#include <ui/page/RaceHUD/TournamentHUD.hpp>
#include <ui/page/RaceMenu/TTPause.hpp>
#include <ui/page/RaceMenu/GPPause.hpp>
#include <ui/page/RaceMenu/VSPause.hpp>
#include <ui/page/RaceMenu/BattlePause.hpp>
#include <ui/page/RaceMenu/TournamentPause.hpp>
#include <ui/page/RaceMenu/TTReplayPause.hpp>
#include <ui/page/RaceMenu/GPReplayPause.hpp>
#include <ui/page/RaceMenu/GhostReplayPause.hpp>
#include <ui/page/RaceMenu/GhostRacePause.hpp>
#include <ui/page/RaceMenu/GhostRaceAbandon.hpp>
#include <ui/page/RaceMenu/GhostRaceQuit.hpp>
#include <ui/page/RaceMenu/TTEnd.hpp>
#include <ui/page/RaceMenu/GPRaceEnd.hpp>
#include <ui/page/RaceMenu/VSRaceEnd.hpp>
#include <ui/page/RaceMenu/BattleEnd.hpp>
#include <ui/page/RaceMenu/BattleFinalRaceEnd.hpp>
#include <ui/page/RaceMenu/MissionEnd.hpp>
#include <ui/page/RaceMenu/TournamentEnd.hpp>
#include <ui/page/RaceMenu/SendTournamentRecord.hpp>
#include <ui/page/RaceMenu/GhostRaceEnd.hpp>
#include <ui/page/RaceMenu/TTFriendGhostEnd.hpp>
#include <ui/page/RaceMenu/CheckRankings.hpp>
#include <ui/page/RaceMenu/QuitConfirmation.hpp>
#include <ui/page/RaceMenu/GoToFriendRoster.hpp>

namespace UI {
static_assert(sizeof(PtmfHolderBase_2A<void, PushButton&, s32>) == 0x4);
} // namespace UI

#include <ui/page/Menu/StartRace.hpp>
#include <ui/page/Menu/MainMenu.hpp>
#include <ui/page/Menu/MenuBG.hpp>
#include <ui/page/Menu/TopMenuOverlay.hpp>
#include <ui/page/Menu/MiiSelect.hpp>
#include <ui/page/Menu/MultiPlayer.hpp>
#include <ui/page/Menu/MultiKartSelect.hpp>
#include <ui/page/Menu/MultiDriftSelect.hpp>
#include <ui/page/Menu/MultiPlayerTeamSelect.hpp>
#include <ui/page/Menu/SinglePlayer.hpp>
#include <ui/page/Menu/GPClassSelect.hpp>
#include <ui/page/Menu/CharacterSelect.hpp>
#include <ui/page/Menu/KartSelect.hpp>
#include <ui/page/Menu/VSModeSelect.hpp>
#include <ui/page/Menu/VSSettings.hpp>
#include <ui/page/Menu/VSTeamsView.hpp>
#include <ui/page/Menu/DriftSelect.hpp>
#include <ui/page/Menu/BattleModeSelect.hpp>
#include <ui/page/Menu/BattleSettings.hpp>
#include <ui/page/Menu/BattleKartSelect.hpp>
#include <ui/page/Menu/Mission.hpp>
#include <ui/page/Menu/CupSelect.hpp>
#include <ui/page/Menu/CourseSelect.hpp>
#include <ui/page/Menu/BattleCupSelect.hpp>
#include <ui/page/Menu/BattleStageSelect.hpp>
#include <ui/page/Menu/MissionTutorial.hpp>
#include <ui/page/Menu/Unlock.hpp>
#include <ui/page/Menu/LicenseRecords.hpp>
#include <ui/page/Leaderboard/CompetitionLeaderboard.hpp>
#include <ui/page/Leaderboard/GPVSLeaderboardTotal.hpp>
#include <ui/page/Leaderboard/GPVSLeaderboardUpdate.hpp>
#include <ui/page/Leaderboard/TTLeaderboard.hpp>
#include <ui/page/Leaderboard/TeamLeaderboard.hpp>
#include <ui/page/Leaderboard/WWLeaderboardUpdate.hpp>
#include <ui/page/Other/ActionLess.hpp>
#include <ui/page/Other/AddMKChannel.hpp>
#include <ui/page/Other/Approve.hpp>
#include <ui/page/Other/Award.hpp>
#include <ui/page/Other/BackModel.hpp>
#include <ui/page/Other/Battery.hpp>
#include <ui/page/Other/Channel.hpp>
#include <ui/page/Other/Corrupt.hpp>
#include <ui/page/Other/Disconnect.hpp>
#include <ui/page/Other/EmptyPage.hpp>
#include <ui/page/Other/Ending.hpp>
#include <ui/page/Other/FriendList.hpp>
#include <ui/page/Other/FriendRoom.hpp>
#include <ui/page/Other/GhostManager.hpp>
#include <ui/page/Other/GhostRace.hpp>
#include <ui/page/Other/GhostRankings.hpp>
#include <ui/page/Other/GhostSelect.hpp>
#include <ui/page/Other/Globe.hpp>
#include <ui/page/Other/GlobeSearch.hpp>
#include <ui/page/Other/LicenseSettings.hpp>
#include <ui/page/Other/LiveViewWaiting.hpp>
#include <ui/page/Other/Message.hpp>
#include <ui/page/Other/ModelRenderer.hpp>
#include <ui/page/Other/Notices.hpp>
#include <ui/page/Other/Options.hpp>
#include <ui/page/Other/RaceIntro.hpp>
#include <ui/page/Other/RankingDetail.hpp>
#include <ui/page/Other/RegisterFriend.hpp>
#include <ui/page/Other/RegisterPad.hpp>
#include <ui/page/Other/SELECTStageMgr.hpp>
#include <ui/page/Other/SendGhost.hpp>
#include <ui/page/Other/Suggest60Hz.hpp>
#include <ui/page/Other/TTSplits.hpp>
#include <ui/page/Other/Title.hpp>
#include <ui/page/Other/ChannelGhostManager.hpp>
#include <ui/page/Other/Unknown.hpp>
#include <ui/page/Other/PageB0.hpp>
#include <ui/page/Other/PageB1.hpp>
#include <ui/page/Other/WatchGhost.hpp>
#include <ui/page/Other/VR.hpp>
#include <ui/page/Other/Votes.hpp>
#include <ui/page/Other/WFCConnect.hpp>
#include <ui/page/Other/WFCMenu.hpp>
#include <ui/page/Other/WWRaceSupporting.hpp>
#include <ui/page/Other/WheelOnlyComp.hpp>
#include <ui/page/Other/WifiVSResults.hpp>
#include <ui/page/Other/Wipe.hpp>
#include <ui/page/Other/YesNo.hpp>

namespace UI {

Page* Section::createPageById(PageId pageId) {
  switch (pageId) {
  case PAGE_EMPTY:
    return new Pages::Empty();
  case PAGE_ESRB_NOTICE:
    return new Pages::ESRBNotice();
  case PAGE_HZ60_SUGGESTION:
    return new Pages::Suggest60Hz();
  case PAGE_CORRUPT_SAVE_MGR:
    return new Pages::CorruptSaveMgr();
  case PAGE_CANNOT_SAVE:
    return new Pages::CannotSave();
  case PAGE_SYSTEM_MEMORY_CORRUPT:
    return new Pages::CorruptMemory();
  case PAGE_MII_DATA_CORRUPT:
    return new Pages::CorruptMiiData();
  case PAGE_GP_INTRO:
    return new Pages::RaceIntro();
  case PAGE_VS_INTRO:
    return new Pages::RaceIntro();
  case PAGE_BATTLE_INTRO:
    return new Pages::RaceIntro();
  case PAGE_MISSION_INTRO:
    return new Pages::RaceIntro();
  case PAGE_TOURNAMENTP_INTRO:
    return new Pages::RaceIntro();
  case PAGE_GP_HUD:
    return new Pages::GPHUD();
  case PAGE_TT_HUD:
    return new Pages::TTHUD();
  case PAGE_P1VS_HUD:
    return new Pages::VSHUD();
  case PAGE_P2VS_HUD:
  case PAGE_P3VS_HUD:
  case PAGE_P4VS_HUD:
    return new Pages::VSMultiHUD();
  case PAGE_P1BATTLE_HUD:
    return new Pages::BattleHUD();
  case PAGE_P2BATTLE_HUD:
  case PAGE_P3BATTLE_HUD:
  case PAGE_P4BATTLE_HUD:
    return new Pages::BattleMultiHUD();
  case PAGE_MISSION_TOURNAMENT_HUD:
    return new Pages::TournamentHUD();
  case PAGE_GP_PAUSE_MENU:
    return new Pages::GPPause();
  case PAGE_VS_RACE_PAUSE_MENU:
    return new Pages::VSPause();
  case PAGE_TT_PAUSE_MENU:
    return new Pages::TTPause();
  case PAGE_BATTLE_PAUSE_MENU:
    return new Pages::BattlePause();
  case PAGE_TOURNAMENT_PAUSE_MENU:
    return new Pages::TournamentPause();
  case PAGE_GHOST_RACE_PAUSE_MENU:
    return new Pages::GhostRacePause();
  case PAGE_ABANDON_GHOST_RACE:
    return new Pages::GhostRaceAbandon();
  case PAGE_QUIT_GHOST_RACE:
    return new Pages::GhostRaceQuit();
  case PAGE_GHOST_REPLAY_PAUSE_MENU:
    return new Pages::GhostReplayPause();
  case PAGE_GP_ENDMENU:
    return new Pages::GPRaceEnd();
  case PAGE_TT_ENDMENU:
    return new Pages::TTEnd();
  case PAGE_VS_RACEENDMENU:
    return new Pages::VSRaceEnd();
  case PAGE_BATTLEENDMENU:
    return new Pages::BattleEnd();
  case PAGE_BATTLE_FINALRACE_ENDMENU:
    return new Pages::BattleFinalRaceEnd();
  case PAGE_MISSION_ENDMENU:
    return new Pages::MissionEnd();
  case PAGE_TOURNAMENT_ENDMENU:
    return new Pages::TournamentEnd();
  case PAGE_GHOST_RACE_ENDMENU:
    return new Pages::GhostRaceEnd();
  case PAGE_GO_TO_FRIEND_ROSTER:
    return new Pages::GoToFriendRoster();
  case PAGE_TT_FRIENDGHOST_END:
    return new Pages::TTFriendGhostEnd();
  case PAGE_SEND_TOURNEY_RECORD:
    return new Pages::SendTournamentRecord();
  case PAGE_CHECK_RANKINGS:
    return new Pages::CheckRankings();
  case PAGE_QUIT_CONFIRMATION:
    return new Pages::QuitConfirmation();
  case PAGE_TT_SPLITS:
    return new Pages::TTSplits();
  case PAGE_TT_LEADERBOARDS:
    return new Pages::TTLeaderboard();
  case PAGE_GPVS_LEADERBOARD_UPDATE:
    return new Pages::GPVSLeaderboardUpdate();
  case PAGE_GPVS_TOTAL_LEADERBOARDS:
    return new Pages::GPVSLeaderboardTotal();
  case PAGE_WW_LEADERBOARDS_UPDATE:
    return new Pages::WWLeaderboardUpdate();
  case PAGE_TEAMVS_TOTAL_LEADERBOARDS:
    return new Pages::TeamVSLeaderboardTotal();
  case PAGE_BATTLE_LEADERBOARDS_UPDATE:
    return new Pages::BattleLeaderboardUpdate();
  case PAGE_BATTLE_TOTAL_LEADERBOARDS:
    return new Pages::BattleLeaderboardTotal();
  case PAGE_COMPETITION_LEADERBOARD:
    return new Pages::CompetitionLeaderboard();
  case PAGE_GP_REPLAY_HUD:
    return new Pages::GPReplayHUD();
  case PAGE_GHOST_RACE_HUD:
    return new Pages::GhostRaceHUD();
  case PAGE_GP_REPLAY_PAUSE:
    return new Pages::GPReplayPause();
  case PAGE_TT_REPLAY_PAUSE:
    return new Pages::TTReplayPause();
  case PAGE_WIPE:
    return new Pages::Wipe();
  case PAGE_AWARD_FADE:
    return new Pages::AwardFade();
  case PAGE_AWARD_RESULTS:
    return new Pages::AwardResults();
  case PAGE_STAFF_ROLL:
    return new Pages::StaffRoll();
  case PAGE_ENDING_MOVIE:
    return new Pages::EndingMovie();
  case PAGE_CONGRATS_AFTER_CREDITS:
    return new Pages::CreditsCongrats();
  case PAGE_WIFI_VS_HUD:
    return new Pages::WifiVSHUD();
  case PAGE_P2WIFI_VS_HUD:
    return new Pages::WifiVSMultiHUD();
  case PAGE_WIFI_FRIENDVS_HUD:
    return new Pages::WifiFriendVSHUD();
  case PAGE_WIFI_FRIENDTEAMVS_HUD:
    return new Pages::WifiFriendTeamVSHUD();
  case PAGE_WIFI_VS_RESULTS:
    return new Pages::WiFiVSResults();
  case PAGE_WWRACEEND_COUNTDOWN:
    return new Pages::WWRaceEndCountDown();
  case PAGE_WWRACEEND_MENU:
    return new Pages::WWRaceEnd();
  case PAGE_WWRACEEND_QUIT:
    return new Pages::WWRaceEndQuit();
  case PAGE_WWRACEEND_WAIT:
    return new Pages::WWRaceEndWait();
  case PAGE_LIVEVS_VIEW_HUD:
    return new Pages::LiveViewHUD();
  case PAGE_LIVEBATTLE_VIEW_HUD:
    return new Pages::LiveBattleViewHUD();
  case PAGE_START_RACE:
    return new Pages::StartRace();
  case PAGE_AUTO_ENDING_TRANSPARENT:
    return new Pages::AutoEndingTransparent();
  case PAGE_MESSAGE_BOX_TRANSPARENT:
    return new Pages::MessageBoxTransparent();
  case PAGE_VOTERANDOM_MESSAGE_BOX:
    return new Pages::YesNoPopUp();
  case PAGE_AUTO_ENDING:
  case PAGE_AUTO_ENDING2:
    return new Pages::AutoEnding();
  case PAGE_MESSAGEBOX:
    return new Pages::MessageBox();
  case PAGE_APPROVE:
    return new Pages::Approve();
  case PAGE_YESNO_FULL:
    return new Pages::YesNoFull();
  case PAGE_BEHIND_MAIN_MENU:
    return new Pages::BehindMainMenu();
  case PAGE_BATTERY_MGR:
    return new Pages::BatteryMgr();
  case PAGE_LOW_BATTERY:
    return new Pages::LowBattery();
  case PAGE_TITLE:
    return new Pages::Title();
  case PAGE_BLURRY_TITLE:
    return new Pages::BlurryTitle();
  case PAGE_TITLE_MOVIE:
    return new Pages::TitleMovie();
  case PAGE_MAIN_MENU:
    return new Pages::MainMenu();
  case PAGE_MENU_BG:
    return new Pages::MenuBG();
  case PAGE_BACKMODEL:
    return new Pages::BackModel();
  case PAGE_OPTIONS_BG:
    return new Pages::MenuBG();
  case PAGE_TOP_MENU_OVERLAY:
    return new Pages::TopMenuOverlay();
  case PAGE_BLINKING_PRESS_A:
    return new Pages::BlinkingPressA();
  case PAGE_MII_SELECT:
    return new Pages::MiiSelect();
  case PAGE_REGISTERED_PADS:
    return new Pages::RegisteredPads();
  case PAGE_REGISTER_PAD:
    return new Pages::RegisterPad();
  case PAGE_PAIR_WII_REMOTES:
    return new Pages::PairWiimotes();
  case PAGE_CONFIRM_PAD:
    return new Pages::ConfirmPads();
  case PAGE_LICENSE_SELECT:
    return new Pages::LicenseSelect();
  case PAGE_LICENSE_CHANGE_MII:
    return new Pages::LicenseChangeMii();
  case PAGE_LICENSE_SETTINGS:
    return new Pages::LicenseSettings();
  case PAGE_ERASE_LICENSE:
    return new Pages::LicenseErase();
  case PAGE_SINGLE_PLAYER_MENU:
    return new Pages::SinglePlayer();
  case PAGE_GP_CLASS_SELECT:
    return new Pages::GPClassSelect();
  case PAGE_CHARACTER_SELECT:
    return new Pages::CharacterSelect();
  case PAGE_KART_SELECT:
    return new Pages::KartSelect();
  case PAGE_DRIFT_SELECT:
    return new Pages::DriftSelect();
  case PAGE_CUP_SELECT:
    return new Pages::CupSelect();
  case PAGE_COURSE_SELECT:
    return new Pages::CourseSelect();
  case PAGE_GHOST_SELECT_SUPPORTING:
    return new Pages::GhostSelectSupporting();
  case PAGE_GHOST_SELECT:
    return new Pages::GhostSelect();
  case PAGE_VS_MODE_SELECT:
    return new Pages::VSModeSelect();
  case PAGE_VS_SETTINGS:
    return new Pages::VSSettings();
  case PAGE_VS_TEAMS_VIEW:
    return new Pages::VSTeamsView();
  case PAGE_BATTLE_MODE_SELECT:
    return new Pages::BattleModeSelect();
  case PAGE_BATTLE_KART_SELECT:
    return new Pages::BattleKartSelect();
  case PAGE_BATTLE_SETTINGS:
    return new Pages::BattleSettings();
  case PAGE_BATTLE_CUP_SELECT:
    return new Pages::BattleCupSelect();
  case PAGE_BATTLE_STAGE_SELECT:
    return new Pages::BattleStageSelect();
  case PAGE_MISSION_LEVEL_SELECT_UNUSED:
    return new Pages::MissionLevelSelect();
  case PAGE_MISSION_SELECT_SUB:
    return new Pages::MissionSelectSub();
  case PAGE_MISSION_INFORMATION_PROMPT:
    return new Pages::MissionInformationPrompt();
  case PAGE_DRIFT_SELECT_WITH_ONE_OPTION:
    return new Pages::MissionDriftSelect();
  case PAGE_MISSION_TUTORIAL:
    return new Pages::MissionTutorial();
  case PAGE_MODEL_RENDERER:
    return new Pages::ModelRenderer();
  case PAGE_MULTIPLAYER_MENU:
    return new Pages::MultiPlayer();
  case PAGE_MULTIPLAYER_KART_SELECT:
    return new Pages::MultiKartSelect();
  case PAGE_MULTIPLAYER_DRIFT_SELECT:
    return new Pages::MultiDriftSelect();
  case PAGE_MULTIPLAYER_TEAM_SELECT:
    return new Pages::MultiTeamSelect();
  case PAGE_WFC_CONNECT:
    return new Pages::WFCConnect();
  case PAGE_WFC_DATA_STATEMENT:
    return new Pages::WFCDataStatement();
  case PAGE_WFC_DATA_ALLOW:
    return new Pages::WFCAllowData();
  case PAGE_WFC_DISCONNECT:
    return new Pages::WFCDisconnect();
  case PAGE_DISCONNECT_MGR:
    return new Pages::DisconnectMgr();
  case PAGE_DISCONNECT_ERROR:
    return new Pages::DisconnectError();
  case PAGE_APPROVE2P_WFC:
    return new Pages::Approve2PWFC();
  case PAGE_WFC_MAIN:
    return new Pages::WFCMainMenu();
  case PAGE_WFC_MODE_SELECT:
    return new Pages::WFCModeSelect();
  case PAGE_WFC_FRIENDS_MENU:
    return new Pages::WFCFriendsMenu();
  case PAGE_MKCHANNEL_FRIENDS_MENU:
    return new Pages::WFCFriendsMenu();
  case PAGE_GLOBE_SEARCH:
    return new Pages::GlobeSearch();
  case PAGE_SELECT_STAGE_MGR:
    return new Pages::SELECTStageMgr();
  case PAGE_VR:
    return new Pages::VR();
  case PAGE_VOTE:
    return new Pages::Vote();
  case PAGE_LIVE_VIEW_WAITING:
    return new Pages::LiveViewWaiting();
  case PAGE_DISABLEHOMEMENU:
    return new Pages::DisableHomeButton();
  case PAGE_GLOBE:
    return new Pages::Globe();
  case PAGE_FRIEND_LIST:
    return new Pages::FriendList();
  case PAGE_FRIEND_INFO:
    return new Pages::FriendInfo();
  case PAGE_FRIEND_REMOVE:
    return new Pages::FriendRemove();
  case PAGE_FRIEND_REMOVING:
    return new Pages::FriendRemoving();
  case PAGE_FRIEND_JOIN_MGR:
    return new Pages::FriendJoinMgr();
  case PAGE_FRIEND_ROOM_WAITING:
    return new Pages::FriendRoomWaiting();
  case PAGE_FRIEND_ROOM_MANAGER:
    return new Pages::FriendRoomManager();
  case PAGE_FRIEND_ROOM:
    return new Pages::FriendRoom();
  case PAGE_FRIEND_ROOM_MESSAGES:
    return new Pages::FriendRoomMessages();
  case PAGE_GHOST_RACE_EXPLANATION:
    return new Pages::GhostRaceExplanation();
  case PAGE_GHOST_RACE_MGR:
    return new Pages::GhostRaceMgr();
  case PAGE_GHOST_RACE_INFO:
    return new Pages::GhostRaceInfo();
  case PAGE_MKCHANNEL:
    return new Pages::Channel();
  case PAGE_CHANNEL_RANKING_CHOICE:
    return new Pages::ChannelRankingChoice();
  case PAGE_CHANNEL_GHOST_CHOICE:
    return new Pages::ChannelGhostChoice();
  case PAGE_REGISTERING_FRIEND:
    return new Pages::RegisteringFriend();
  case PAGE_REGISTER_FRIEND:
    return new Pages::RegisterFriend();
  case PAGE_GHOST_MANAGER:
    return new Pages::GhostManager();
  case PAGE_COURSE_RANKING_GRAPH:
  case PAGE_COMPETITION_GHOST_SCATTER_PLOT:
    return new Pages::RankingGraph();
  case PAGE_AA:
    return new Pages::RankingBackground();
  case PAGE_MKCHANNEL_TOP_MENU:
    return new Pages::TopMenuOverlay();
  case PAGE_MKCHANNEL_BEHIND_0xAD:
    return new Pages::ChannelGhostManager();
  case PAGE_MKCHANNEL_GHOST_CHALLENGEWATCH:
    return new Pages::ChannelGhostMenu();
  case PAGE_AE:
    return new Pages::RankingTopTenDownload();
  case PAGE_AF:
    return new Pages::RankingDetail();
  case PAGE_B0:
    return new Pages::PageB0();
  case PAGE_B1:
    return new Pages::PageB1();
  case PAGE_B2:
    return new Pages::PageB2();
  case PAGE_RESIDES_BEHIND_0x4F_LOADS_0xB4:
    return new Pages::DownloadedGhostManager();
  case PAGE_MKCHANNEL_DLD_GHOST_LIST:
    return new Pages::DownloadedGhostSelect();
  case PAGE_MKCHANNEL_ERASE_GHOST:
    return new Pages::DownloadedGhostErase();
  case PAGE_B6:
    return new Pages::SendGhost();
  case PAGE_B7:
    return new Pages::PageB7();
  case PAGE_B8:
    return new Pages::PageB8();
  case PAGE_B9:
    return new Pages::PageB9();
  case PAGE_COMPETITION_FOR_WHEEL_ONLY:
    return new Pages::WheelOnlyComp();
  case PAGE_BB:
    return new Pages::TopMenuOverlay();
  case PAGE_BC:
    return new Pages::PageBC();
  case PAGE_BD:
    return new Pages::PageBD();
  case PAGE_BE:
    return new Pages::PageBE();
  case PAGE_MESSAGE_BOARD_INVITATION:
    return new Pages::MessageBoardInvitation();
  case PAGE_OPTIONS:
    return new Pages::Options();
  case PAGE_WIFI_OPTIONS:
    return new Pages::WiFiOptions();
  case PAGE_OPTION_EXPLANATION:
    return new Pages::OptionExplanation();
  case PAGE_OPTIONS_2CHOICES:
  case PAGE_OPTIONS_3CHOICES:
    return new Pages::OptionChoice();
  case PAGE_REGION_OPTIONS:
    return new Pages::RegionOptions();
  case PAGE_MASTER_OPTIONS:
    return new Pages::MasterOptions();
  case PAGE_LARGE_INFO_BOX_WITH_SPINNER:
    return new Pages::AutoEnding();
  case PAGE_OPTIONS_MESSAGEBOX:
    return new Pages::MessageBox();
  case PAGE_INFO_BOX_WITH_OK_PROMPT:
    return new Pages::Approve();
  case PAGE_MKCHANNEL_EXPLANATION:
    return new Pages::MKChannelExplanation();
  case PAGE_ADD_MKCHANNEL_PROMPT:
    return new Pages::AddMKChannel();
  case PAGE_DRAWS_BENEATH_SECTION_OPTIONS:
    return new Pages::TopMenuOverlay();
  case PAGE_UNLOCK:
    return new Pages::Unlock();
  case PAGE_OVERALL_RECORDS:
  case PAGE_FAVOURITES:
  case PAGE_FRIEND_RECORDS:
  case PAGE_WFC_RECORDS:
  case PAGE_OTHER_RECORDS:
    return new Pages::LicenseRecords();
  default:
    return nullptr;
  }
}

void Section::createSectionPages(SectionId sectionId) {
  switch (sectionId) {
  case SECTION_TEST_6:
    createAndInitPage(PAGE_EMPTY);
    break;
  case SECTION_TEST_7:
    createAndInitPage(PAGE_EMPTY);
    break;
  case SECTION_TEST_8:
    createAndInitPage(PAGE_EMPTY);
    break;
  case SECTION_TEST_9:
    createAndInitPage(PAGE_EMPTY);
    break;
  case SECTION_TEST_A:
    createAndInitPage(PAGE_EMPTY);
    break;
  case SECTION_TEST_B:
    createAndInitPage(PAGE_EMPTY);
    break;
  case SECTION_TEST_C:
    createAndInitPage(PAGE_EMPTY);
    break;
  case SECTION_TEST_D:
    createAndInitPage(PAGE_EMPTY);
    break;
  case SECTION_TEST_E:
    createAndInitPage(PAGE_EMPTY);
    break;
  case SECTION_TEST_F:
    createAndInitPage(PAGE_EMPTY);
    break;
  case SECTION_CREATE_NEW_SAVE:
    createAndInitPage(PAGE_CORRUPT_SAVE_MGR);
    createAndInitPage(PAGE_AUTO_ENDING);
    createAndInitPage(PAGE_OPTIONS_BG);
    break;
  case SECTION_CORRUPT_SAVE:
    createAndInitPage(PAGE_CORRUPT_SAVE_MGR);
    createAndInitPage(PAGE_AUTO_ENDING);
    createAndInitPage(PAGE_YESNO_FULL);
    createAndInitPage(PAGE_OPTIONS_BG);
    break;
  case SECTION_COUNTRY_CHANGED:
    createAndInitPage(PAGE_CORRUPT_SAVE_MGR);
    createAndInitPage(PAGE_AUTO_ENDING);
    createAndInitPage(PAGE_YESNO_FULL);
    createAndInitPage(PAGE_OPTIONS_BG);
    break;
  case SECTION_GAME_CANNOT_BE_SAVED:
    createAndInitPage(PAGE_CANNOT_SAVE);
    createAndInitPage(PAGE_YESNO_FULL);
    createAndInitPage(PAGE_OPTIONS_BG);
    break;
  case SECTION_CANNOT_ACCESS_SYSTEM_MEMORY:
    createAndInitPage(PAGE_SYSTEM_MEMORY_CORRUPT);
    createAndInitPage(PAGE_OPTIONS_BG);
    break;
  case SECTION_CANNOT_ACCESS_MII_DATA:
    createAndInitPage(PAGE_MII_DATA_CORRUPT);
    createAndInitPage(PAGE_OPTIONS_BG);
    break;
  case SECTION_ESRB_NOTICE:
    createAndInitPage(PAGE_ESRB_NOTICE);
    break;
  case SECTION_RECOMMEND_60HZ_1:
    createAndInitPage(PAGE_HZ60_SUGGESTION);
    break;
  case SECTION_RECOMMEND_60HZ_2:
    createAndInitPage(PAGE_HZ60_SUGGESTION);
    break;
  case SECTION_GP_INTRO:
    createAndInitPage(PAGE_GP_INTRO);
    break;
  case SECTION_VS_RACE_INTRO:
    createAndInitPage(PAGE_VS_INTRO);
    break;
  case SECTION_BALLOON_BATTLE_INTRO:
    createAndInitPage(PAGE_BATTLE_INTRO);
    break;
  case SECTION_MISSION_BOSS_INTRO:
    createAndInitPage(PAGE_MISSION_INTRO);
    break;
  case SECTION_COMPETITON_BOSS_INTRO:
    createAndInitPage(PAGE_TOURNAMENTP_INTRO);
    break;
  case SECTION_GP:
    createAndInitPage(PAGE_GP_HUD);
    createAndInitPage(PAGE_GP_PAUSE_MENU);
    createAndInitPage(PAGE_GP_ENDMENU);
    createAndInitPage(PAGE_QUIT_CONFIRMATION);
    createAndInitPage(PAGE_GPVS_LEADERBOARD_UPDATE);
    createAndInitPage(PAGE_GPVS_TOTAL_LEADERBOARDS);
    createAndInitPage(PAGE_WIPE);
    break;
  case SECTION_TT:
    createAndInitPage(PAGE_TT_HUD);
    createAndInitPage(PAGE_TT_PAUSE_MENU);
    createAndInitPage(PAGE_TT_ENDMENU);
    createAndInitPage(PAGE_TT_FRIENDGHOST_END);
    createAndInitPage(PAGE_CHECK_RANKINGS);
    createAndInitPage(PAGE_TT_SPLITS);
    createAndInitPage(PAGE_TT_LEADERBOARDS);
    createAndInitPage(PAGE_WIPE);
    createAndInitPage(PAGE_GHOST_MANAGER);
    break;
  case SECTION_P1VS:
    createAndInitPage(PAGE_P1VS_HUD);
    createAndInitPage(PAGE_VS_RACE_PAUSE_MENU);
    createAndInitPage(PAGE_VS_RACEENDMENU);
    createAndInitPage(PAGE_GPVS_LEADERBOARD_UPDATE);
    createAndInitPage(PAGE_GPVS_TOTAL_LEADERBOARDS);
    createAndInitPage(PAGE_WIPE);
    break;
  case SECTION_P2VS:
    createAndInitPage(PAGE_P2VS_HUD);
    createAndInitPage(PAGE_VS_RACE_PAUSE_MENU);
    createAndInitPage(PAGE_VS_RACEENDMENU);
    createAndInitPage(PAGE_QUIT_CONFIRMATION);
    createAndInitPage(PAGE_GPVS_LEADERBOARD_UPDATE);
    createAndInitPage(PAGE_GPVS_TOTAL_LEADERBOARDS);
    createAndInitPage(PAGE_WIPE);
    break;
  case SECTION_P3VS:
    createAndInitPage(PAGE_P3VS_HUD);
    createAndInitPage(PAGE_VS_RACE_PAUSE_MENU);
    createAndInitPage(PAGE_VS_RACEENDMENU);
    createAndInitPage(PAGE_QUIT_CONFIRMATION);
    createAndInitPage(PAGE_GPVS_LEADERBOARD_UPDATE);
    createAndInitPage(PAGE_GPVS_TOTAL_LEADERBOARDS);
    createAndInitPage(PAGE_WIPE);
    break;
  case SECTION_P4VS:
    createAndInitPage(PAGE_P4VS_HUD);
    createAndInitPage(PAGE_VS_RACE_PAUSE_MENU);
    createAndInitPage(PAGE_VS_RACEENDMENU);
    createAndInitPage(PAGE_QUIT_CONFIRMATION);
    createAndInitPage(PAGE_GPVS_LEADERBOARD_UPDATE);
    createAndInitPage(PAGE_GPVS_TOTAL_LEADERBOARDS);
    createAndInitPage(PAGE_WIPE);
    break;
  case SECTION_P1TEAM_VS:
    createAndInitPage(PAGE_P1VS_HUD);
    createAndInitPage(PAGE_VS_RACE_PAUSE_MENU);
    createAndInitPage(PAGE_VS_RACEENDMENU);
    createAndInitPage(PAGE_GPVS_LEADERBOARD_UPDATE);
    createAndInitPage(PAGE_TEAMVS_TOTAL_LEADERBOARDS);
    createAndInitPage(PAGE_WIPE);
    break;
  case SECTION_P2TEAM_VS:
    createAndInitPage(PAGE_P2VS_HUD);
    createAndInitPage(PAGE_VS_RACE_PAUSE_MENU);
    createAndInitPage(PAGE_VS_RACEENDMENU);
    createAndInitPage(PAGE_QUIT_CONFIRMATION);
    createAndInitPage(PAGE_GPVS_LEADERBOARD_UPDATE);
    createAndInitPage(PAGE_TEAMVS_TOTAL_LEADERBOARDS);
    createAndInitPage(PAGE_WIPE);
    break;
  case SECTION_P3TEAM_VS:
    createAndInitPage(PAGE_P3VS_HUD);
    createAndInitPage(PAGE_VS_RACE_PAUSE_MENU);
    createAndInitPage(PAGE_VS_RACEENDMENU);
    createAndInitPage(PAGE_QUIT_CONFIRMATION);
    createAndInitPage(PAGE_GPVS_LEADERBOARD_UPDATE);
    createAndInitPage(PAGE_TEAMVS_TOTAL_LEADERBOARDS);
    createAndInitPage(PAGE_WIPE);
    break;
  case SECTION_P4TEAM_VS:
    createAndInitPage(PAGE_P4VS_HUD);
    createAndInitPage(PAGE_VS_RACE_PAUSE_MENU);
    createAndInitPage(PAGE_VS_RACEENDMENU);
    createAndInitPage(PAGE_QUIT_CONFIRMATION);
    createAndInitPage(PAGE_GPVS_LEADERBOARD_UPDATE);
    createAndInitPage(PAGE_TEAMVS_TOTAL_LEADERBOARDS);
    createAndInitPage(PAGE_WIPE);
    break;
  case SECTION_P1BATTLE:
    createAndInitPage(PAGE_P1BATTLE_HUD);
    createAndInitPage(PAGE_BATTLE_PAUSE_MENU);
    createAndInitPage(PAGE_BATTLEENDMENU);
    createAndInitPage(PAGE_BATTLE_FINALRACE_ENDMENU);
    createAndInitPage(PAGE_BATTLE_LEADERBOARDS_UPDATE);
    createAndInitPage(PAGE_BATTLE_TOTAL_LEADERBOARDS);
    createAndInitPage(PAGE_WIPE);
    break;
  case SECTION_P2BATTLE:
    createAndInitPage(PAGE_P2BATTLE_HUD);
    createAndInitPage(PAGE_BATTLE_PAUSE_MENU);
    createAndInitPage(PAGE_BATTLEENDMENU);
    createAndInitPage(PAGE_BATTLE_FINALRACE_ENDMENU);
    createAndInitPage(PAGE_QUIT_CONFIRMATION);
    createAndInitPage(PAGE_BATTLE_LEADERBOARDS_UPDATE);
    createAndInitPage(PAGE_BATTLE_TOTAL_LEADERBOARDS);
    createAndInitPage(PAGE_WIPE);
    break;
  case SECTION_P3BATTLE:
    createAndInitPage(PAGE_P3BATTLE_HUD);
    createAndInitPage(PAGE_BATTLE_PAUSE_MENU);
    createAndInitPage(PAGE_BATTLEENDMENU);
    createAndInitPage(PAGE_BATTLE_FINALRACE_ENDMENU);
    createAndInitPage(PAGE_QUIT_CONFIRMATION);
    createAndInitPage(PAGE_BATTLE_LEADERBOARDS_UPDATE);
    createAndInitPage(PAGE_BATTLE_TOTAL_LEADERBOARDS);
    createAndInitPage(PAGE_WIPE);
    break;
  case SECTION_P4BATTLE:
    createAndInitPage(PAGE_P4BATTLE_HUD);
    createAndInitPage(PAGE_BATTLE_PAUSE_MENU);
    createAndInitPage(PAGE_BATTLEENDMENU);
    createAndInitPage(PAGE_BATTLE_FINALRACE_ENDMENU);
    createAndInitPage(PAGE_QUIT_CONFIRMATION);
    createAndInitPage(PAGE_BATTLE_LEADERBOARDS_UPDATE);
    createAndInitPage(PAGE_BATTLE_TOTAL_LEADERBOARDS);
    createAndInitPage(PAGE_WIPE);
    break;
  case SECTION_MISSION_MODE:
    createAndInitPage(PAGE_MISSION_TOURNAMENT_HUD);
    createAndInitPage(PAGE_TOURNAMENT_PAUSE_MENU);
    createAndInitPage(PAGE_MISSION_ENDMENU);
    createAndInitPage(PAGE_QUIT_CONFIRMATION);
    createAndInitPage(PAGE_WIPE);
    break;
  case SECTION_TOURNAMENT:
    createAndInitPage(PAGE_MISSION_TOURNAMENT_HUD);
    createAndInitPage(PAGE_TOURNAMENT_PAUSE_MENU);
    createAndInitPage(PAGE_TOURNAMENT_ENDMENU);
    createAndInitPage(PAGE_SEND_TOURNEY_RECORD);
    createAndInitPage(PAGE_COMPETITION_LEADERBOARD);
    createAndInitPage(PAGE_WIPE);
    break;
  case SECTION_GP_REPLAY:
    createAndInitPage(PAGE_QUIT_CONFIRMATION);
    createAndInitPage(PAGE_GP_REPLAY_HUD);
    createAndInitPage(PAGE_GP_REPLAY_PAUSE);
    createAndInitPage(PAGE_WIPE);
    break;
  case SECTION_TT_REPLAY:
    createAndInitPage(PAGE_TT_ENDMENU);
    createAndInitPage(PAGE_CHECK_RANKINGS);
    createAndInitPage(PAGE_GHOST_RACE_HUD);
    createAndInitPage(PAGE_TT_REPLAY_PAUSE);
    createAndInitPage(PAGE_WIPE);
    createAndInitPage(PAGE_GHOST_MANAGER);
    break;
  case SECTION_GHOST_RACE_1:
    createAndInitPage(PAGE_TT_HUD);
    createAndInitPage(PAGE_GHOST_RACE_PAUSE_MENU);
    createAndInitPage(PAGE_ABANDON_GHOST_RACE);
    createAndInitPage(PAGE_QUIT_GHOST_RACE);
    createAndInitPage(PAGE_GHOST_RACE_ENDMENU);
    createAndInitPage(PAGE_GO_TO_FRIEND_ROSTER);
    createAndInitPage(PAGE_QUIT_CONFIRMATION);
    createAndInitPage(PAGE_TT_SPLITS);
    createAndInitPage(PAGE_TT_LEADERBOARDS);
    createAndInitPage(PAGE_WIPE);
    break;
  case SECTION_GHOST_RACE_2:
    createAndInitPage(PAGE_TT_HUD);
    createAndInitPage(PAGE_GHOST_RACE_PAUSE_MENU);
    createAndInitPage(PAGE_ABANDON_GHOST_RACE);
    createAndInitPage(PAGE_QUIT_GHOST_RACE);
    createAndInitPage(PAGE_GHOST_RACE_ENDMENU);
    createAndInitPage(PAGE_GO_TO_FRIEND_ROSTER);
    createAndInitPage(PAGE_QUIT_CONFIRMATION);
    createAndInitPage(PAGE_TT_SPLITS);
    createAndInitPage(PAGE_TT_LEADERBOARDS);
    createAndInitPage(PAGE_WIPE);
    createAndInitPage(PAGE_DISCONNECT_MGR);
    break;
  case SECTION_WATCH_GHOST_FROM_CHANNEL:
    createAndInitPage(PAGE_GHOST_REPLAY_PAUSE_MENU);
    createAndInitPage(PAGE_QUIT_CONFIRMATION);
    createAndInitPage(PAGE_GHOST_RACE_HUD);
    createAndInitPage(PAGE_WIPE);
    createAndInitPage(PAGE_GHOST_MANAGER);
    break;
  case SECTION_WATCH_GHOST_FROM_DOWNLOADS:
    createAndInitPage(PAGE_GHOST_REPLAY_PAUSE_MENU);
    createAndInitPage(PAGE_QUIT_CONFIRMATION);
    createAndInitPage(PAGE_GHOST_RACE_HUD);
    createAndInitPage(PAGE_WIPE);
    createAndInitPage(PAGE_GHOST_MANAGER);
    break;
  case SECTION_WATCH_GHOST_FROM_MENU:
    createAndInitPage(PAGE_GHOST_REPLAY_PAUSE_MENU);
    createAndInitPage(PAGE_QUIT_CONFIRMATION);
    createAndInitPage(PAGE_GHOST_RACE_HUD);
    createAndInitPage(PAGE_WIPE);
    createAndInitPage(PAGE_GHOST_MANAGER);
    break;
  case SECTION_GP_AWARD:
    createAndInitPage(PAGE_AWARD_FADE);
    createAndInitPage(PAGE_AWARD_RESULTS);
    break;
  case SECTION_VS_RACE_AWARD:
    createAndInitPage(PAGE_AWARD_FADE);
    createAndInitPage(PAGE_AWARD_RESULTS);
    break;
  case SECTION_AWARD_37:
    createAndInitPage(PAGE_AWARD_FADE);
    createAndInitPage(PAGE_AWARD_RESULTS);
    break;
  case SECTION_AWARD_38:
    createAndInitPage(PAGE_AWARD_FADE);
    createAndInitPage(PAGE_AWARD_RESULTS);
    break;
  case SECTION_ENDING_NORMAL_A:
    createAndInitPage(PAGE_STAFF_ROLL);
    break;
  case SECTION_ENDING_TRUE_A:
    createAndInitPage(PAGE_STAFF_ROLL);
    break;
  case SECTION_ENDING_NORMAL_B:
    createAndInitPage(PAGE_STAFF_ROLL);
    createAndInitPage(PAGE_ENDING_MOVIE);
    break;
  case SECTION_ENDING_TRUE_B:
    createAndInitPage(PAGE_STAFF_ROLL);
    createAndInitPage(PAGE_ENDING_MOVIE);
    break;
  case SECTION_CONGRATULATIONS:
    createAndInitPage(PAGE_CONGRATS_AFTER_CREDITS);
    createAndInitPage(PAGE_AUTO_ENDING);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_YESNO_FULL);
    createAndInitPage(PAGE_MODEL_RENDERER);
    break;
  case SECTION_CONGRATULATIONS_COMPLETE:
    createAndInitPage(PAGE_CONGRATS_AFTER_CREDITS);
    createAndInitPage(PAGE_AUTO_ENDING);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_YESNO_FULL);
    createAndInitPage(PAGE_MODEL_RENDERER);
    break;
  case SECTION_MAIN_MENU_FROM_BOOT:
    createAndInitPage(PAGE_MESSAGE_BOX_TRANSPARENT);
    createAndInitPage(PAGE_APPROVE);
    createAndInitPage(PAGE_BEHIND_MAIN_MENU);
    createAndInitPage(PAGE_BATTERY_MGR);
    createAndInitPage(PAGE_LOW_BATTERY);
    createAndInitPage(PAGE_TITLE);
    createAndInitPage(PAGE_BLURRY_TITLE);
    createAndInitPage(PAGE_TITLE_MOVIE);
    createAndInitPage(PAGE_MAIN_MENU);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_LICENSE_SELECT);
    break;
  case SECTION_MAIN_MENU_FROM_RESET:
    createAndInitPage(PAGE_MESSAGE_BOX_TRANSPARENT);
    createAndInitPage(PAGE_APPROVE);
    createAndInitPage(PAGE_BEHIND_MAIN_MENU);
    createAndInitPage(PAGE_BATTERY_MGR);
    createAndInitPage(PAGE_LOW_BATTERY);
    createAndInitPage(PAGE_TITLE);
    createAndInitPage(PAGE_BLURRY_TITLE);
    createAndInitPage(PAGE_TITLE_MOVIE);
    createAndInitPage(PAGE_MAIN_MENU);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_LICENSE_SELECT);
    break;
  case SECTION_MAIN_MENU_FROM_MENU:
    createAndInitPage(PAGE_MESSAGE_BOX_TRANSPARENT);
    createAndInitPage(PAGE_APPROVE);
    createAndInitPage(PAGE_BEHIND_MAIN_MENU);
    createAndInitPage(PAGE_BATTERY_MGR);
    createAndInitPage(PAGE_LOW_BATTERY);
    createAndInitPage(PAGE_TITLE);
    createAndInitPage(PAGE_BLURRY_TITLE);
    createAndInitPage(PAGE_TITLE_MOVIE);
    createAndInitPage(PAGE_MAIN_MENU);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_LICENSE_SELECT);
    break;
  case SECTION_MAIN_MENU_FROM_NEW_LICENSE:
    createAndInitPage(PAGE_MESSAGE_BOX_TRANSPARENT);
    createAndInitPage(PAGE_APPROVE);
    createAndInitPage(PAGE_BEHIND_MAIN_MENU);
    createAndInitPage(PAGE_BATTERY_MGR);
    createAndInitPage(PAGE_LOW_BATTERY);
    createAndInitPage(PAGE_TITLE);
    createAndInitPage(PAGE_BLURRY_TITLE);
    createAndInitPage(PAGE_TITLE_MOVIE);
    createAndInitPage(PAGE_MAIN_MENU);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_LICENSE_SELECT);
    break;
  case SECTION_MAIN_MENU_FROM_LICENSE:
    createAndInitPage(PAGE_MESSAGE_BOX_TRANSPARENT);
    createAndInitPage(PAGE_APPROVE);
    createAndInitPage(PAGE_BEHIND_MAIN_MENU);
    createAndInitPage(PAGE_BATTERY_MGR);
    createAndInitPage(PAGE_LOW_BATTERY);
    createAndInitPage(PAGE_TITLE);
    createAndInitPage(PAGE_BLURRY_TITLE);
    createAndInitPage(PAGE_TITLE_MOVIE);
    createAndInitPage(PAGE_MAIN_MENU);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_LICENSE_SELECT);
    break;
  case SECTION_DEMO:
    createAndInitPage(PAGE_WIPE);
    createAndInitPage(PAGE_BLINKING_PRESS_A);
    break;
  case SECTION_MII_SELECT_1:
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_APPROVE);
    createAndInitPage(PAGE_OPTIONS_BG);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_MII_SELECT);
    createAndInitPage(PAGE_LICENSE_CHANGE_MII);
    break;
  case SECTION_MII_SELECT_2:
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_APPROVE);
    createAndInitPage(PAGE_OPTIONS_BG);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_MII_SELECT);
    createAndInitPage(PAGE_LICENSE_CHANGE_MII);
    break;
  case SECTION_LICENSE_SETTINGS_MENU:
    createAndInitPage(PAGE_VOTERANDOM_MESSAGE_BOX);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_APPROVE);
    createAndInitPage(PAGE_OPTIONS_BG);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_MII_SELECT);
    createAndInitPage(PAGE_LICENSE_CHANGE_MII);
    createAndInitPage(PAGE_LICENSE_SETTINGS);
    createAndInitPage(PAGE_ERASE_LICENSE);
    createAndInitPage(PAGE_OVERALL_RECORDS);
    createAndInitPage(PAGE_FAVOURITES);
    createAndInitPage(PAGE_FRIEND_RECORDS);
    createAndInitPage(PAGE_WFC_RECORDS);
    createAndInitPage(PAGE_OTHER_RECORDS);
    break;
  case SECTION_SINGLE_P_FROM_MENU:
    createAndInitPage(PAGE_START_RACE);
    createAndInitPage(PAGE_MESSAGE_BOX_TRANSPARENT);
    createAndInitPage(PAGE_AUTO_ENDING);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_APPROVE);
    createAndInitPage(PAGE_YESNO_FULL);
    createAndInitPage(PAGE_BACKMODEL);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_SINGLE_PLAYER_MENU);
    createAndInitPage(PAGE_GP_CLASS_SELECT);
    createAndInitPage(PAGE_CHARACTER_SELECT);
    createAndInitPage(PAGE_KART_SELECT);
    createAndInitPage(PAGE_DRIFT_SELECT);
    createAndInitPage(PAGE_CUP_SELECT);
    createAndInitPage(PAGE_COURSE_SELECT);
    createAndInitPage(PAGE_GHOST_SELECT_SUPPORTING);
    createAndInitPage(PAGE_GHOST_SELECT);
    createAndInitPage(PAGE_VS_MODE_SELECT);
    createAndInitPage(PAGE_VS_SETTINGS);
    createAndInitPage(PAGE_VS_TEAMS_VIEW);
    createAndInitPage(PAGE_BATTLE_MODE_SELECT);
    createAndInitPage(PAGE_BATTLE_KART_SELECT);
    createAndInitPage(PAGE_BATTLE_SETTINGS);
    createAndInitPage(PAGE_BATTLE_CUP_SELECT);
    createAndInitPage(PAGE_BATTLE_STAGE_SELECT);
    createAndInitPage(PAGE_MODEL_RENDERER);
    createAndInitPage(PAGE_GHOST_MANAGER);
    break;
  case SECTION_SINGLE_P_TT_CHANGE_CHARA:
    createAndInitPage(PAGE_START_RACE);
    createAndInitPage(PAGE_MESSAGE_BOX_TRANSPARENT);
    createAndInitPage(PAGE_AUTO_ENDING);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_APPROVE);
    createAndInitPage(PAGE_YESNO_FULL);
    createAndInitPage(PAGE_BACKMODEL);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_SINGLE_PLAYER_MENU);
    createAndInitPage(PAGE_GP_CLASS_SELECT);
    createAndInitPage(PAGE_CHARACTER_SELECT);
    createAndInitPage(PAGE_KART_SELECT);
    createAndInitPage(PAGE_DRIFT_SELECT);
    createAndInitPage(PAGE_CUP_SELECT);
    createAndInitPage(PAGE_COURSE_SELECT);
    createAndInitPage(PAGE_GHOST_SELECT_SUPPORTING);
    createAndInitPage(PAGE_GHOST_SELECT);
    createAndInitPage(PAGE_VS_MODE_SELECT);
    createAndInitPage(PAGE_VS_SETTINGS);
    createAndInitPage(PAGE_VS_TEAMS_VIEW);
    createAndInitPage(PAGE_BATTLE_MODE_SELECT);
    createAndInitPage(PAGE_BATTLE_KART_SELECT);
    createAndInitPage(PAGE_BATTLE_SETTINGS);
    createAndInitPage(PAGE_BATTLE_CUP_SELECT);
    createAndInitPage(PAGE_BATTLE_STAGE_SELECT);
    createAndInitPage(PAGE_MODEL_RENDERER);
    createAndInitPage(PAGE_GHOST_MANAGER);
    break;
  case SECTION_SINGLE_P_TT_CHANGE_COURSE:
    createAndInitPage(PAGE_START_RACE);
    createAndInitPage(PAGE_MESSAGE_BOX_TRANSPARENT);
    createAndInitPage(PAGE_AUTO_ENDING);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_APPROVE);
    createAndInitPage(PAGE_YESNO_FULL);
    createAndInitPage(PAGE_BACKMODEL);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_SINGLE_PLAYER_MENU);
    createAndInitPage(PAGE_GP_CLASS_SELECT);
    createAndInitPage(PAGE_CHARACTER_SELECT);
    createAndInitPage(PAGE_KART_SELECT);
    createAndInitPage(PAGE_DRIFT_SELECT);
    createAndInitPage(PAGE_CUP_SELECT);
    createAndInitPage(PAGE_COURSE_SELECT);
    createAndInitPage(PAGE_GHOST_SELECT_SUPPORTING);
    createAndInitPage(PAGE_GHOST_SELECT);
    createAndInitPage(PAGE_VS_MODE_SELECT);
    createAndInitPage(PAGE_VS_SETTINGS);
    createAndInitPage(PAGE_VS_TEAMS_VIEW);
    createAndInitPage(PAGE_BATTLE_MODE_SELECT);
    createAndInitPage(PAGE_BATTLE_KART_SELECT);
    createAndInitPage(PAGE_BATTLE_SETTINGS);
    createAndInitPage(PAGE_BATTLE_CUP_SELECT);
    createAndInitPage(PAGE_BATTLE_STAGE_SELECT);
    createAndInitPage(PAGE_MODEL_RENDERER);
    createAndInitPage(PAGE_GHOST_MANAGER);
    break;
  case SECTION_SINGLE_P_VS_NEXT_RACE:
    createAndInitPage(PAGE_START_RACE);
    createAndInitPage(PAGE_VOTERANDOM_MESSAGE_BOX);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_APPROVE);
    createAndInitPage(PAGE_YESNO_FULL);
    createAndInitPage(PAGE_BACKMODEL);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_CUP_SELECT);
    createAndInitPage(PAGE_COURSE_SELECT);
    createAndInitPage(PAGE_MODEL_RENDERER);
    createAndInitPage(PAGE_GHOST_MANAGER);
    break;
  case SECTION_SINGLE_P_BT_NEXT_BATTLE:
    createAndInitPage(PAGE_START_RACE);
    createAndInitPage(PAGE_VOTERANDOM_MESSAGE_BOX);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_APPROVE);
    createAndInitPage(PAGE_YESNO_FULL);
    createAndInitPage(PAGE_BACKMODEL);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_BATTLE_CUP_SELECT);
    createAndInitPage(PAGE_BATTLE_STAGE_SELECT);
    createAndInitPage(PAGE_MODEL_RENDERER);
    createAndInitPage(PAGE_GHOST_MANAGER);
    break;
  case SECTION_SINGLE_P_MR_CHOOSE_MISSION:
    createAndInitPage(PAGE_START_RACE);
    createAndInitPage(PAGE_MESSAGE_BOX_TRANSPARENT);
    createAndInitPage(PAGE_AUTO_ENDING);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_APPROVE);
    createAndInitPage(PAGE_YESNO_FULL);
    createAndInitPage(PAGE_BACKMODEL);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_SINGLE_PLAYER_MENU);
    createAndInitPage(PAGE_GP_CLASS_SELECT);
    createAndInitPage(PAGE_CHARACTER_SELECT);
    createAndInitPage(PAGE_KART_SELECT);
    createAndInitPage(PAGE_DRIFT_SELECT);
    createAndInitPage(PAGE_CUP_SELECT);
    createAndInitPage(PAGE_COURSE_SELECT);
    createAndInitPage(PAGE_GHOST_SELECT_SUPPORTING);
    createAndInitPage(PAGE_GHOST_SELECT);
    createAndInitPage(PAGE_VS_MODE_SELECT);
    createAndInitPage(PAGE_VS_SETTINGS);
    createAndInitPage(PAGE_VS_TEAMS_VIEW);
    createAndInitPage(PAGE_BATTLE_MODE_SELECT);
    createAndInitPage(PAGE_BATTLE_KART_SELECT);
    createAndInitPage(PAGE_BATTLE_SETTINGS);
    createAndInitPage(PAGE_BATTLE_CUP_SELECT);
    createAndInitPage(PAGE_BATTLE_STAGE_SELECT);
    createAndInitPage(PAGE_MODEL_RENDERER);
    createAndInitPage(PAGE_GHOST_MANAGER);
    break;
  case SECTION_SINGLE_P_CHAN_RACE_GHOST:
    createAndInitPage(PAGE_START_RACE);
    createAndInitPage(PAGE_MESSAGE_BOX_TRANSPARENT);
    createAndInitPage(PAGE_BACKMODEL);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_CHARACTER_SELECT);
    createAndInitPage(PAGE_KART_SELECT);
    createAndInitPage(PAGE_DRIFT_SELECT);
    createAndInitPage(PAGE_MODEL_RENDERER);
    createAndInitPage(PAGE_GHOST_MANAGER);
    break;
  case SECTION_SINGLE_P_LB_RACE_GHOST:
    createAndInitPage(PAGE_START_RACE);
    createAndInitPage(PAGE_MESSAGE_BOX_TRANSPARENT);
    createAndInitPage(PAGE_BACKMODEL);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_CHARACTER_SELECT);
    createAndInitPage(PAGE_KART_SELECT);
    createAndInitPage(PAGE_DRIFT_SELECT);
    createAndInitPage(PAGE_MODEL_RENDERER);
    createAndInitPage(PAGE_GHOST_MANAGER);
    break;
  case SECTION_SINGLE_P_LIST_RACE_GHOST:
    createAndInitPage(PAGE_START_RACE);
    createAndInitPage(PAGE_MESSAGE_BOX_TRANSPARENT);
    createAndInitPage(PAGE_BACKMODEL);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_CHARACTER_SELECT);
    createAndInitPage(PAGE_KART_SELECT);
    createAndInitPage(PAGE_DRIFT_SELECT);
    createAndInitPage(PAGE_MODEL_RENDERER);
    createAndInitPage(PAGE_GHOST_MANAGER);
    break;
  case SECTION_SEND_GHOST_TO_FRIEND:
    createAndInitPage(PAGE_AUTO_ENDING);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_BACKMODEL);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_GHOST_MANAGER);
    createAndInitPage(PAGE_B6);
    break;
  case SECTION_RACE_GHOST_FROM_CHAN_BOOT:
    createAndInitPage(PAGE_AUTO_ENDING);
    createAndInitPage(PAGE_BACKMODEL);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_GHOST_MANAGER);
    createAndInitPage(PAGE_B1);
    createAndInitPage(PAGE_B2);
    break;
  case SECTION_WATCH_REPLAY_FROM_CHAN_BOOT:
    createAndInitPage(PAGE_AUTO_ENDING);
    createAndInitPage(PAGE_BACKMODEL);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_GHOST_MANAGER);
    createAndInitPage(PAGE_B1);
    createAndInitPage(PAGE_B2);
    break;
  case SECTION_LOCAL_MULTIPLAYER:
    createAndInitPage(PAGE_START_RACE);
    createAndInitPage(PAGE_AUTO_ENDING_TRANSPARENT);
    createAndInitPage(PAGE_MESSAGE_BOX_TRANSPARENT);
    createAndInitPage(PAGE_APPROVE);
    createAndInitPage(PAGE_BACKMODEL);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_MII_SELECT);
    createAndInitPage(PAGE_REGISTERED_PADS);
    createAndInitPage(PAGE_REGISTER_PAD);
    createAndInitPage(PAGE_PAIR_WII_REMOTES);
    createAndInitPage(PAGE_CONFIRM_PAD);
    createAndInitPage(PAGE_CHARACTER_SELECT);
    createAndInitPage(PAGE_CUP_SELECT);
    createAndInitPage(PAGE_COURSE_SELECT);
    createAndInitPage(PAGE_VS_MODE_SELECT);
    createAndInitPage(PAGE_VS_SETTINGS);
    createAndInitPage(PAGE_VS_TEAMS_VIEW);
    createAndInitPage(PAGE_BATTLE_MODE_SELECT);
    createAndInitPage(PAGE_BATTLE_SETTINGS);
    createAndInitPage(PAGE_BATTLE_CUP_SELECT);
    createAndInitPage(PAGE_BATTLE_STAGE_SELECT);
    createAndInitPage(PAGE_MODEL_RENDERER);
    createAndInitPage(PAGE_MULTIPLAYER_MENU);
    createAndInitPage(PAGE_MULTIPLAYER_KART_SELECT);
    createAndInitPage(PAGE_MULTIPLAYER_DRIFT_SELECT);
    createAndInitPage(PAGE_MULTIPLAYER_TEAM_SELECT);
    break;
  case SECTION_P1_WIFI:
    createAndInitPage(PAGE_AUTO_ENDING_TRANSPARENT);
    createAndInitPage(PAGE_MESSAGE_BOX_TRANSPARENT);
    createAndInitPage(PAGE_VOTERANDOM_MESSAGE_BOX);
    createAndInitPage(PAGE_AUTO_ENDING);
    createAndInitPage(PAGE_AUTO_ENDING2);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_APPROVE);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_CHARACTER_SELECT);
    createAndInitPage(PAGE_KART_SELECT);
    createAndInitPage(PAGE_DRIFT_SELECT);
    createAndInitPage(PAGE_BATTLE_KART_SELECT);
    createAndInitPage(PAGE_MODEL_RENDERER);
    createAndInitPage(PAGE_WFC_CONNECT);
    createAndInitPage(PAGE_WFC_DATA_STATEMENT);
    createAndInitPage(PAGE_WFC_DATA_ALLOW);
    createAndInitPage(PAGE_WFC_DISCONNECT);
    createAndInitPage(PAGE_DISCONNECT_MGR);
    createAndInitPage(PAGE_DISCONNECT_ERROR);
    createAndInitPage(PAGE_WFC_MAIN);
    createAndInitPage(PAGE_WFC_MODE_SELECT);
    createAndInitPage(PAGE_WFC_FRIENDS_MENU);
    createAndInitPage(PAGE_GLOBE_SEARCH);
    createAndInitPage(PAGE_GLOBE);
    createAndInitPage(PAGE_FRIEND_LIST);
    createAndInitPage(PAGE_FRIEND_INFO);
    createAndInitPage(PAGE_FRIEND_REMOVE);
    createAndInitPage(PAGE_FRIEND_REMOVING);
    createAndInitPage(PAGE_FRIEND_ROOM_WAITING);
    createAndInitPage(PAGE_FRIEND_ROOM_MANAGER);
    createAndInitPage(PAGE_FRIEND_ROOM);
    createAndInitPage(PAGE_FRIEND_ROOM_MESSAGES);
    createAndInitPage(PAGE_REGISTERING_FRIEND);
    createAndInitPage(PAGE_REGISTER_FRIEND);
    createAndInitPage(PAGE_GHOST_MANAGER);
    break;
  case SECTION_P1_WIFI_FROM_FROOM_RACE:
    createAndInitPage(PAGE_AUTO_ENDING_TRANSPARENT);
    createAndInitPage(PAGE_MESSAGE_BOX_TRANSPARENT);
    createAndInitPage(PAGE_VOTERANDOM_MESSAGE_BOX);
    createAndInitPage(PAGE_AUTO_ENDING);
    createAndInitPage(PAGE_AUTO_ENDING2);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_APPROVE);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_CHARACTER_SELECT);
    createAndInitPage(PAGE_KART_SELECT);
    createAndInitPage(PAGE_DRIFT_SELECT);
    createAndInitPage(PAGE_BATTLE_KART_SELECT);
    createAndInitPage(PAGE_MODEL_RENDERER);
    createAndInitPage(PAGE_WFC_CONNECT);
    createAndInitPage(PAGE_WFC_DATA_STATEMENT);
    createAndInitPage(PAGE_WFC_DATA_ALLOW);
    createAndInitPage(PAGE_WFC_DISCONNECT);
    createAndInitPage(PAGE_DISCONNECT_MGR);
    createAndInitPage(PAGE_DISCONNECT_ERROR);
    createAndInitPage(PAGE_WFC_MAIN);
    createAndInitPage(PAGE_WFC_MODE_SELECT);
    createAndInitPage(PAGE_WFC_FRIENDS_MENU);
    createAndInitPage(PAGE_GLOBE_SEARCH);
    createAndInitPage(PAGE_GLOBE);
    createAndInitPage(PAGE_FRIEND_LIST);
    createAndInitPage(PAGE_FRIEND_INFO);
    createAndInitPage(PAGE_FRIEND_REMOVE);
    createAndInitPage(PAGE_FRIEND_REMOVING);
    createAndInitPage(PAGE_FRIEND_ROOM_WAITING);
    createAndInitPage(PAGE_FRIEND_ROOM_MANAGER);
    createAndInitPage(PAGE_FRIEND_ROOM);
    createAndInitPage(PAGE_FRIEND_ROOM_MESSAGES);
    createAndInitPage(PAGE_REGISTERING_FRIEND);
    createAndInitPage(PAGE_REGISTER_FRIEND);
    createAndInitPage(PAGE_GHOST_MANAGER);
    break;
  case SECTION_P1_WIFI_FROM_FIND_FRIEND:
    createAndInitPage(PAGE_AUTO_ENDING_TRANSPARENT);
    createAndInitPage(PAGE_MESSAGE_BOX_TRANSPARENT);
    createAndInitPage(PAGE_VOTERANDOM_MESSAGE_BOX);
    createAndInitPage(PAGE_AUTO_ENDING);
    createAndInitPage(PAGE_AUTO_ENDING2);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_APPROVE);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_CHARACTER_SELECT);
    createAndInitPage(PAGE_KART_SELECT);
    createAndInitPage(PAGE_DRIFT_SELECT);
    createAndInitPage(PAGE_BATTLE_KART_SELECT);
    createAndInitPage(PAGE_MODEL_RENDERER);
    createAndInitPage(PAGE_WFC_CONNECT);
    createAndInitPage(PAGE_WFC_DATA_STATEMENT);
    createAndInitPage(PAGE_WFC_DATA_ALLOW);
    createAndInitPage(PAGE_WFC_DISCONNECT);
    createAndInitPage(PAGE_DISCONNECT_MGR);
    createAndInitPage(PAGE_DISCONNECT_ERROR);
    createAndInitPage(PAGE_WFC_MAIN);
    createAndInitPage(PAGE_WFC_MODE_SELECT);
    createAndInitPage(PAGE_WFC_FRIENDS_MENU);
    createAndInitPage(PAGE_GLOBE_SEARCH);
    createAndInitPage(PAGE_GLOBE);
    createAndInitPage(PAGE_FRIEND_LIST);
    createAndInitPage(PAGE_FRIEND_INFO);
    createAndInitPage(PAGE_FRIEND_REMOVE);
    createAndInitPage(PAGE_FRIEND_REMOVING);
    createAndInitPage(PAGE_FRIEND_ROOM_WAITING);
    createAndInitPage(PAGE_FRIEND_ROOM_MANAGER);
    createAndInitPage(PAGE_FRIEND_ROOM);
    createAndInitPage(PAGE_FRIEND_ROOM_MESSAGES);
    createAndInitPage(PAGE_REGISTERING_FRIEND);
    createAndInitPage(PAGE_REGISTER_FRIEND);
    createAndInitPage(PAGE_GHOST_MANAGER);
    break;
  case SECTION_P1_WIFI_VS_VOTING:
    createAndInitPage(PAGE_VOTERANDOM_MESSAGE_BOX);
    createAndInitPage(PAGE_AUTO_ENDING2);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_BACKMODEL);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_CUP_SELECT);
    createAndInitPage(PAGE_COURSE_SELECT);
    createAndInitPage(PAGE_MODEL_RENDERER);
    createAndInitPage(PAGE_DISCONNECT_MGR);
    createAndInitPage(PAGE_SELECT_STAGE_MGR);
    createAndInitPage(PAGE_VR);
    createAndInitPage(PAGE_VOTE);
    break;
  case SECTION_P1_WIFI_BATTLE_VOTING:
    createAndInitPage(PAGE_VOTERANDOM_MESSAGE_BOX);
    createAndInitPage(PAGE_AUTO_ENDING2);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_BACKMODEL);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_BATTLE_CUP_SELECT);
    createAndInitPage(PAGE_BATTLE_STAGE_SELECT);
    createAndInitPage(PAGE_MODEL_RENDERER);
    createAndInitPage(PAGE_DISCONNECT_MGR);
    createAndInitPage(PAGE_SELECT_STAGE_MGR);
    createAndInitPage(PAGE_VR);
    createAndInitPage(PAGE_VOTE);
    break;
  case SECTION_P2_WIFI_SELECT_MII:
    createAndInitPage(PAGE_APPROVE);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_MII_SELECT);
    createAndInitPage(PAGE_REGISTERED_PADS);
    createAndInitPage(PAGE_REGISTER_PAD);
    createAndInitPage(PAGE_PAIR_WII_REMOTES);
    createAndInitPage(PAGE_CONFIRM_PAD);
    createAndInitPage(PAGE_APPROVE2P_WFC);
    break;
  case SECTION_P2_WIFI:
    createAndInitPage(PAGE_AUTO_ENDING_TRANSPARENT);
    createAndInitPage(PAGE_MESSAGE_BOX_TRANSPARENT);
    createAndInitPage(PAGE_VOTERANDOM_MESSAGE_BOX);
    createAndInitPage(PAGE_AUTO_ENDING);
    createAndInitPage(PAGE_AUTO_ENDING2);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_APPROVE);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_CHARACTER_SELECT);
    createAndInitPage(PAGE_BATTLE_KART_SELECT);
    createAndInitPage(PAGE_MODEL_RENDERER);
    createAndInitPage(PAGE_MULTIPLAYER_KART_SELECT);
    createAndInitPage(PAGE_MULTIPLAYER_DRIFT_SELECT);
    createAndInitPage(PAGE_WFC_CONNECT);
    createAndInitPage(PAGE_WFC_DATA_STATEMENT);
    createAndInitPage(PAGE_WFC_DATA_ALLOW);
    createAndInitPage(PAGE_WFC_DISCONNECT);
    createAndInitPage(PAGE_DISCONNECT_MGR);
    createAndInitPage(PAGE_DISCONNECT_ERROR);
    createAndInitPage(PAGE_WFC_MAIN);
    createAndInitPage(PAGE_WFC_MODE_SELECT);
    createAndInitPage(PAGE_WFC_FRIENDS_MENU);
    createAndInitPage(PAGE_GLOBE_SEARCH);
    createAndInitPage(PAGE_GLOBE);
    createAndInitPage(PAGE_FRIEND_LIST);
    createAndInitPage(PAGE_FRIEND_INFO);
    createAndInitPage(PAGE_FRIEND_REMOVE);
    createAndInitPage(PAGE_FRIEND_REMOVING);
    createAndInitPage(PAGE_FRIEND_ROOM_WAITING);
    createAndInitPage(PAGE_FRIEND_ROOM_MANAGER);
    createAndInitPage(PAGE_FRIEND_ROOM);
    createAndInitPage(PAGE_FRIEND_ROOM_MESSAGES);
    createAndInitPage(PAGE_REGISTERING_FRIEND);
    createAndInitPage(PAGE_REGISTER_FRIEND);
    createAndInitPage(PAGE_GHOST_MANAGER);
    break;
  case SECTION_P2_WIFI_FROM_FROOM_RACE:
    createAndInitPage(PAGE_AUTO_ENDING_TRANSPARENT);
    createAndInitPage(PAGE_MESSAGE_BOX_TRANSPARENT);
    createAndInitPage(PAGE_VOTERANDOM_MESSAGE_BOX);
    createAndInitPage(PAGE_AUTO_ENDING);
    createAndInitPage(PAGE_AUTO_ENDING2);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_APPROVE);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_CHARACTER_SELECT);
    createAndInitPage(PAGE_BATTLE_KART_SELECT);
    createAndInitPage(PAGE_MODEL_RENDERER);
    createAndInitPage(PAGE_MULTIPLAYER_KART_SELECT);
    createAndInitPage(PAGE_MULTIPLAYER_DRIFT_SELECT);
    createAndInitPage(PAGE_WFC_CONNECT);
    createAndInitPage(PAGE_WFC_DATA_STATEMENT);
    createAndInitPage(PAGE_WFC_DATA_ALLOW);
    createAndInitPage(PAGE_WFC_DISCONNECT);
    createAndInitPage(PAGE_DISCONNECT_MGR);
    createAndInitPage(PAGE_DISCONNECT_ERROR);
    createAndInitPage(PAGE_WFC_MAIN);
    createAndInitPage(PAGE_WFC_MODE_SELECT);
    createAndInitPage(PAGE_WFC_FRIENDS_MENU);
    createAndInitPage(PAGE_GLOBE_SEARCH);
    createAndInitPage(PAGE_GLOBE);
    createAndInitPage(PAGE_FRIEND_LIST);
    createAndInitPage(PAGE_FRIEND_INFO);
    createAndInitPage(PAGE_FRIEND_REMOVE);
    createAndInitPage(PAGE_FRIEND_REMOVING);
    createAndInitPage(PAGE_FRIEND_ROOM_WAITING);
    createAndInitPage(PAGE_FRIEND_ROOM_MANAGER);
    createAndInitPage(PAGE_FRIEND_ROOM);
    createAndInitPage(PAGE_FRIEND_ROOM_MESSAGES);
    createAndInitPage(PAGE_REGISTERING_FRIEND);
    createAndInitPage(PAGE_REGISTER_FRIEND);
    createAndInitPage(PAGE_GHOST_MANAGER);
    break;
  case SECTION_P2_WIFI_FROM_FIND_FRIEND:
    createAndInitPage(PAGE_AUTO_ENDING_TRANSPARENT);
    createAndInitPage(PAGE_MESSAGE_BOX_TRANSPARENT);
    createAndInitPage(PAGE_VOTERANDOM_MESSAGE_BOX);
    createAndInitPage(PAGE_AUTO_ENDING);
    createAndInitPage(PAGE_AUTO_ENDING2);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_APPROVE);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_CHARACTER_SELECT);
    createAndInitPage(PAGE_BATTLE_KART_SELECT);
    createAndInitPage(PAGE_MODEL_RENDERER);
    createAndInitPage(PAGE_MULTIPLAYER_KART_SELECT);
    createAndInitPage(PAGE_MULTIPLAYER_DRIFT_SELECT);
    createAndInitPage(PAGE_WFC_CONNECT);
    createAndInitPage(PAGE_WFC_DATA_STATEMENT);
    createAndInitPage(PAGE_WFC_DATA_ALLOW);
    createAndInitPage(PAGE_WFC_DISCONNECT);
    createAndInitPage(PAGE_DISCONNECT_MGR);
    createAndInitPage(PAGE_DISCONNECT_ERROR);
    createAndInitPage(PAGE_WFC_MAIN);
    createAndInitPage(PAGE_WFC_MODE_SELECT);
    createAndInitPage(PAGE_WFC_FRIENDS_MENU);
    createAndInitPage(PAGE_GLOBE_SEARCH);
    createAndInitPage(PAGE_GLOBE);
    createAndInitPage(PAGE_FRIEND_LIST);
    createAndInitPage(PAGE_FRIEND_INFO);
    createAndInitPage(PAGE_FRIEND_REMOVE);
    createAndInitPage(PAGE_FRIEND_REMOVING);
    createAndInitPage(PAGE_FRIEND_ROOM_WAITING);
    createAndInitPage(PAGE_FRIEND_ROOM_MANAGER);
    createAndInitPage(PAGE_FRIEND_ROOM);
    createAndInitPage(PAGE_FRIEND_ROOM_MESSAGES);
    createAndInitPage(PAGE_REGISTERING_FRIEND);
    createAndInitPage(PAGE_REGISTER_FRIEND);
    createAndInitPage(PAGE_GHOST_MANAGER);
    break;
  case SECTION_P2_WIFI_VS_VOTING:
    createAndInitPage(PAGE_VOTERANDOM_MESSAGE_BOX);
    createAndInitPage(PAGE_AUTO_ENDING2);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_BACKMODEL);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_CUP_SELECT);
    createAndInitPage(PAGE_COURSE_SELECT);
    createAndInitPage(PAGE_MODEL_RENDERER);
    createAndInitPage(PAGE_DISCONNECT_MGR);
    createAndInitPage(PAGE_SELECT_STAGE_MGR);
    createAndInitPage(PAGE_VR);
    createAndInitPage(PAGE_VOTE);
    break;
  case SECTION_P2_WIFI_BATTLE_VOTING:
    createAndInitPage(PAGE_VOTERANDOM_MESSAGE_BOX);
    createAndInitPage(PAGE_AUTO_ENDING2);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_BACKMODEL);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_BATTLE_CUP_SELECT);
    createAndInitPage(PAGE_BATTLE_STAGE_SELECT);
    createAndInitPage(PAGE_MODEL_RENDERER);
    createAndInitPage(PAGE_DISCONNECT_MGR);
    createAndInitPage(PAGE_SELECT_STAGE_MGR);
    createAndInitPage(PAGE_VR);
    createAndInitPage(PAGE_VOTE);
    break;
  case SECTION_P1_WIFI_FROOM_VS_VOTING:
    createAndInitPage(PAGE_VOTERANDOM_MESSAGE_BOX);
    createAndInitPage(PAGE_AUTO_ENDING2);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_BACKMODEL);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_CUP_SELECT);
    createAndInitPage(PAGE_COURSE_SELECT);
    createAndInitPage(PAGE_MODEL_RENDERER);
    createAndInitPage(PAGE_DISCONNECT_MGR);
    createAndInitPage(PAGE_SELECT_STAGE_MGR);
    createAndInitPage(PAGE_VR);
    createAndInitPage(PAGE_VOTE);
    break;
  case SECTION_P1_WIFI_FROOM_TEAMVS_VOTING:
    createAndInitPage(PAGE_VOTERANDOM_MESSAGE_BOX);
    createAndInitPage(PAGE_AUTO_ENDING2);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_BACKMODEL);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_CUP_SELECT);
    createAndInitPage(PAGE_COURSE_SELECT);
    createAndInitPage(PAGE_MODEL_RENDERER);
    createAndInitPage(PAGE_DISCONNECT_MGR);
    createAndInitPage(PAGE_SELECT_STAGE_MGR);
    createAndInitPage(PAGE_VR);
    createAndInitPage(PAGE_VOTE);
    break;
  case SECTION_P1_WIFI_FROOM_BALLOON_VOTING:
    createAndInitPage(PAGE_VOTERANDOM_MESSAGE_BOX);
    createAndInitPage(PAGE_AUTO_ENDING2);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_BACKMODEL);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_BATTLE_CUP_SELECT);
    createAndInitPage(PAGE_BATTLE_STAGE_SELECT);
    createAndInitPage(PAGE_MODEL_RENDERER);
    createAndInitPage(PAGE_DISCONNECT_MGR);
    createAndInitPage(PAGE_SELECT_STAGE_MGR);
    createAndInitPage(PAGE_VR);
    createAndInitPage(PAGE_VOTE);
    break;
  case SECTION_P1_WIFI_FROOM_COIN_VOTING:
    createAndInitPage(PAGE_VOTERANDOM_MESSAGE_BOX);
    createAndInitPage(PAGE_AUTO_ENDING2);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_BACKMODEL);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_BATTLE_CUP_SELECT);
    createAndInitPage(PAGE_BATTLE_STAGE_SELECT);
    createAndInitPage(PAGE_MODEL_RENDERER);
    createAndInitPage(PAGE_DISCONNECT_MGR);
    createAndInitPage(PAGE_SELECT_STAGE_MGR);
    createAndInitPage(PAGE_VR);
    createAndInitPage(PAGE_VOTE);
    break;
  case SECTION_P2_WIFI_FROOM_VS_VOTING:
    createAndInitPage(PAGE_VOTERANDOM_MESSAGE_BOX);
    createAndInitPage(PAGE_AUTO_ENDING2);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_BACKMODEL);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_CUP_SELECT);
    createAndInitPage(PAGE_COURSE_SELECT);
    createAndInitPage(PAGE_MODEL_RENDERER);
    createAndInitPage(PAGE_DISCONNECT_MGR);
    createAndInitPage(PAGE_SELECT_STAGE_MGR);
    createAndInitPage(PAGE_VR);
    createAndInitPage(PAGE_VOTE);
    break;
  case SECTION_P2_WIFI_FROOM_TEAMVS_VOTING:
    createAndInitPage(PAGE_VOTERANDOM_MESSAGE_BOX);
    createAndInitPage(PAGE_AUTO_ENDING2);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_BACKMODEL);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_CUP_SELECT);
    createAndInitPage(PAGE_COURSE_SELECT);
    createAndInitPage(PAGE_MODEL_RENDERER);
    createAndInitPage(PAGE_DISCONNECT_MGR);
    createAndInitPage(PAGE_SELECT_STAGE_MGR);
    createAndInitPage(PAGE_VR);
    createAndInitPage(PAGE_VOTE);
    break;
  case SECTION_P2_WIFI_FROOM_BALLOON_VOTING:
    createAndInitPage(PAGE_VOTERANDOM_MESSAGE_BOX);
    createAndInitPage(PAGE_AUTO_ENDING2);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_BACKMODEL);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_BATTLE_CUP_SELECT);
    createAndInitPage(PAGE_BATTLE_STAGE_SELECT);
    createAndInitPage(PAGE_MODEL_RENDERER);
    createAndInitPage(PAGE_DISCONNECT_MGR);
    createAndInitPage(PAGE_SELECT_STAGE_MGR);
    createAndInitPage(PAGE_VR);
    createAndInitPage(PAGE_VOTE);
    break;
  case SECTION_P2_WIFI_FROOM_COIN_VOTING:
    createAndInitPage(PAGE_VOTERANDOM_MESSAGE_BOX);
    createAndInitPage(PAGE_AUTO_ENDING2);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_BACKMODEL);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_BATTLE_CUP_SELECT);
    createAndInitPage(PAGE_BATTLE_STAGE_SELECT);
    createAndInitPage(PAGE_MODEL_RENDERER);
    createAndInitPage(PAGE_DISCONNECT_MGR);
    createAndInitPage(PAGE_SELECT_STAGE_MGR);
    createAndInitPage(PAGE_VR);
    createAndInitPage(PAGE_VOTE);
    break;
  case SECTION_P1_WIFI_VS:
    createAndInitPage(PAGE_WW_LEADERBOARDS_UPDATE);
    createAndInitPage(PAGE_WIPE);
    createAndInitPage(PAGE_WIFI_VS_HUD);
    createAndInitPage(PAGE_WWRACEEND_COUNTDOWN);
    createAndInitPage(PAGE_WWRACEEND_MENU);
    createAndInitPage(PAGE_WWRACEEND_QUIT);
    createAndInitPage(PAGE_WWRACEEND_WAIT);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_DISCONNECT_MGR);
    createAndInitPage(PAGE_DISABLEHOMEMENU);
    break;
  case SECTION_P2_WIFI_VS:
    createAndInitPage(PAGE_WW_LEADERBOARDS_UPDATE);
    createAndInitPage(PAGE_WIPE);
    createAndInitPage(PAGE_P2WIFI_VS_HUD);
    createAndInitPage(PAGE_WWRACEEND_COUNTDOWN);
    createAndInitPage(PAGE_WWRACEEND_MENU);
    createAndInitPage(PAGE_WWRACEEND_QUIT);
    createAndInitPage(PAGE_WWRACEEND_WAIT);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_DISCONNECT_MGR);
    createAndInitPage(PAGE_DISABLEHOMEMENU);
    break;
  case SECTION_P1_WIFI_VS_LIVEVIEW:
    createAndInitPage(PAGE_WIPE);
    createAndInitPage(PAGE_WWRACEEND_WAIT);
    createAndInitPage(PAGE_LIVEVS_VIEW_HUD);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_DISCONNECT_MGR);
    createAndInitPage(PAGE_LIVE_VIEW_WAITING);
    createAndInitPage(PAGE_DISABLEHOMEMENU);
    break;
  case SECTION_P2_WIFI_VS_LIVEVIEW:
    createAndInitPage(PAGE_WIPE);
    createAndInitPage(PAGE_WWRACEEND_WAIT);
    createAndInitPage(PAGE_LIVEVS_VIEW_HUD);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_DISCONNECT_MGR);
    createAndInitPage(PAGE_LIVE_VIEW_WAITING);
    createAndInitPage(PAGE_DISABLEHOMEMENU);
    break;
  case SECTION_P1_WIFI_BT:
    createAndInitPage(PAGE_P1BATTLE_HUD);
    createAndInitPage(PAGE_WW_LEADERBOARDS_UPDATE);
    createAndInitPage(PAGE_BATTLE_LEADERBOARDS_UPDATE);
    createAndInitPage(PAGE_WIPE);
    createAndInitPage(PAGE_WWRACEEND_COUNTDOWN);
    createAndInitPage(PAGE_WWRACEEND_MENU);
    createAndInitPage(PAGE_WWRACEEND_QUIT);
    createAndInitPage(PAGE_WWRACEEND_WAIT);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_DISCONNECT_MGR);
    createAndInitPage(PAGE_DISABLEHOMEMENU);
    break;
  case SECTION_P2_WIFI_BT:
    createAndInitPage(PAGE_P2BATTLE_HUD);
    createAndInitPage(PAGE_WW_LEADERBOARDS_UPDATE);
    createAndInitPage(PAGE_BATTLE_LEADERBOARDS_UPDATE);
    createAndInitPage(PAGE_WIPE);
    createAndInitPage(PAGE_WWRACEEND_COUNTDOWN);
    createAndInitPage(PAGE_WWRACEEND_MENU);
    createAndInitPage(PAGE_WWRACEEND_QUIT);
    createAndInitPage(PAGE_WWRACEEND_WAIT);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_DISCONNECT_MGR);
    createAndInitPage(PAGE_DISABLEHOMEMENU);
    break;
  case SECTION_P1_WIFI_BT_LIVEVIEW:
    createAndInitPage(PAGE_BATTLE_LEADERBOARDS_UPDATE);
    createAndInitPage(PAGE_WIPE);
    createAndInitPage(PAGE_WWRACEEND_WAIT);
    createAndInitPage(PAGE_LIVEBATTLE_VIEW_HUD);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_DISCONNECT_MGR);
    createAndInitPage(PAGE_LIVE_VIEW_WAITING);
    createAndInitPage(PAGE_DISABLEHOMEMENU);
    break;
  case SECTION_P2_WIFI_BT_LIVEVIEW:
    createAndInitPage(PAGE_BATTLE_LEADERBOARDS_UPDATE);
    createAndInitPage(PAGE_WIPE);
    createAndInitPage(PAGE_WWRACEEND_WAIT);
    createAndInitPage(PAGE_LIVEBATTLE_VIEW_HUD);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_DISCONNECT_MGR);
    createAndInitPage(PAGE_LIVE_VIEW_WAITING);
    createAndInitPage(PAGE_DISABLEHOMEMENU);
    break;
  case SECTION_P1_WIFI_FRIEND_VS:
    createAndInitPage(PAGE_GPVS_LEADERBOARD_UPDATE);
    createAndInitPage(PAGE_GPVS_TOTAL_LEADERBOARDS);
    createAndInitPage(PAGE_WIPE);
    createAndInitPage(PAGE_WIFI_FRIENDVS_HUD);
    createAndInitPage(PAGE_WIFI_VS_RESULTS);
    createAndInitPage(PAGE_WWRACEEND_WAIT);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_DISCONNECT_MGR);
    createAndInitPage(PAGE_DISABLEHOMEMENU);
    break;
  case SECTION_P1_WIFI_FRIEND_TEAMVS:
    createAndInitPage(PAGE_GPVS_LEADERBOARD_UPDATE);
    createAndInitPage(PAGE_TEAMVS_TOTAL_LEADERBOARDS);
    createAndInitPage(PAGE_WIPE);
    createAndInitPage(PAGE_WIFI_FRIENDVS_HUD);
    createAndInitPage(PAGE_WIFI_VS_RESULTS);
    createAndInitPage(PAGE_WWRACEEND_WAIT);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_DISCONNECT_MGR);
    createAndInitPage(PAGE_DISABLEHOMEMENU);
    break;
  case SECTION_P1_WIFI_FRIEND_BALLOON:
    createAndInitPage(PAGE_P1BATTLE_HUD);
    createAndInitPage(PAGE_BATTLE_LEADERBOARDS_UPDATE);
    createAndInitPage(PAGE_BATTLE_TOTAL_LEADERBOARDS);
    createAndInitPage(PAGE_WIPE);
    createAndInitPage(PAGE_WIFI_VS_RESULTS);
    createAndInitPage(PAGE_WWRACEEND_WAIT);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_DISCONNECT_MGR);
    createAndInitPage(PAGE_DISABLEHOMEMENU);
    break;
  case SECTION_P1_WIFI_FRIEND_COIN:
    createAndInitPage(PAGE_P1BATTLE_HUD);
    createAndInitPage(PAGE_BATTLE_LEADERBOARDS_UPDATE);
    createAndInitPage(PAGE_BATTLE_TOTAL_LEADERBOARDS);
    createAndInitPage(PAGE_WIPE);
    createAndInitPage(PAGE_WIFI_VS_RESULTS);
    createAndInitPage(PAGE_WWRACEEND_WAIT);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_DISCONNECT_MGR);
    createAndInitPage(PAGE_DISABLEHOMEMENU);
    break;
  case SECTION_P2_WIFI_FRIEND_VS:
    createAndInitPage(PAGE_GPVS_LEADERBOARD_UPDATE);
    createAndInitPage(PAGE_GPVS_TOTAL_LEADERBOARDS);
    createAndInitPage(PAGE_WIPE);
    createAndInitPage(PAGE_WIFI_FRIENDTEAMVS_HUD);
    createAndInitPage(PAGE_WIFI_VS_RESULTS);
    createAndInitPage(PAGE_WWRACEEND_WAIT);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_DISCONNECT_MGR);
    createAndInitPage(PAGE_DISABLEHOMEMENU);
    break;
  case SECTION_P2_WIFI_FRIEND_TEAMVS:
    createAndInitPage(PAGE_GPVS_LEADERBOARD_UPDATE);
    createAndInitPage(PAGE_TEAMVS_TOTAL_LEADERBOARDS);
    createAndInitPage(PAGE_WIPE);
    createAndInitPage(PAGE_WIFI_FRIENDTEAMVS_HUD);
    createAndInitPage(PAGE_WIFI_VS_RESULTS);
    createAndInitPage(PAGE_WWRACEEND_WAIT);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_DISCONNECT_MGR);
    createAndInitPage(PAGE_DISABLEHOMEMENU);
    break;
  case SECTION_P2_WIFI_FRIEND_BALLOON:
    createAndInitPage(PAGE_P2BATTLE_HUD);
    createAndInitPage(PAGE_BATTLE_LEADERBOARDS_UPDATE);
    createAndInitPage(PAGE_BATTLE_TOTAL_LEADERBOARDS);
    createAndInitPage(PAGE_WIPE);
    createAndInitPage(PAGE_WIFI_VS_RESULTS);
    createAndInitPage(PAGE_WWRACEEND_WAIT);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_DISCONNECT_MGR);
    createAndInitPage(PAGE_DISABLEHOMEMENU);
    break;
  case SECTION_P2_WIFI_FRIEND_COIN:
    createAndInitPage(PAGE_P2BATTLE_HUD);
    createAndInitPage(PAGE_BATTLE_LEADERBOARDS_UPDATE);
    createAndInitPage(PAGE_BATTLE_TOTAL_LEADERBOARDS);
    createAndInitPage(PAGE_WIPE);
    createAndInitPage(PAGE_WIFI_VS_RESULTS);
    createAndInitPage(PAGE_WWRACEEND_WAIT);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_DISCONNECT_MGR);
    createAndInitPage(PAGE_DISABLEHOMEMENU);
    break;
  case SECTION_WIFI_DISCONNECT_ERROR:
    createAndInitPage(PAGE_OPTIONS_BG);
    createAndInitPage(PAGE_DISCONNECT_ERROR);
    break;
  case SECTION_WIFI_DISCONNECT_GENERAL:
    createAndInitPage(PAGE_OPTIONS_BG);
    createAndInitPage(PAGE_DISCONNECT_ERROR);
    break;
  case SECTION_CHANNEL_FROM_MENU:
    createAndInitPage(PAGE_MESSAGE_BOX_TRANSPARENT);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_APPROVE);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_MKCHANNEL);
    createAndInitPage(PAGE_CHANNEL_RANKING_CHOICE);
    createAndInitPage(PAGE_CHANNEL_GHOST_CHOICE);
    break;
  case SECTION_CHANNEL_FROM_CHECK_RANKINGS:
    createAndInitPage(PAGE_MESSAGE_BOX_TRANSPARENT);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_APPROVE);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_MKCHANNEL);
    createAndInitPage(PAGE_CHANNEL_RANKING_CHOICE);
    createAndInitPage(PAGE_CHANNEL_GHOST_CHOICE);
    break;
  case SECTION_CHANNEL_FROM_DOWNLOADS:
    createAndInitPage(PAGE_MESSAGE_BOX_TRANSPARENT);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_APPROVE);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_MKCHANNEL);
    createAndInitPage(PAGE_CHANNEL_RANKING_CHOICE);
    createAndInitPage(PAGE_CHANNEL_GHOST_CHOICE);
    break;
  case SECTION_TIME_TRIAL_LEADERBOARDS:
    createAndInitPage(PAGE_VOTERANDOM_MESSAGE_BOX);
    createAndInitPage(PAGE_AUTO_ENDING);
    createAndInitPage(PAGE_AUTO_ENDING2);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_APPROVE);
    createAndInitPage(PAGE_CUP_SELECT);
    createAndInitPage(PAGE_COURSE_SELECT);
    createAndInitPage(PAGE_WFC_CONNECT);
    createAndInitPage(PAGE_WFC_DATA_STATEMENT);
    createAndInitPage(PAGE_WFC_DATA_ALLOW);
    createAndInitPage(PAGE_DISCONNECT_MGR);
    createAndInitPage(PAGE_DISCONNECT_ERROR);
    createAndInitPage(PAGE_GLOBE);
    createAndInitPage(PAGE_GHOST_MANAGER);
    createAndInitPage(PAGE_COURSE_RANKING_GRAPH);
    createAndInitPage(PAGE_AA);
    createAndInitPage(PAGE_MKCHANNEL_TOP_MENU);
    createAndInitPage(PAGE_MKCHANNEL_BEHIND_0xAD);
    createAndInitPage(PAGE_MKCHANNEL_GHOST_CHALLENGEWATCH);
    createAndInitPage(PAGE_AE);
    createAndInitPage(PAGE_AF);
    break;
  case SECTION_TOURNAMENT_LEADERBOARDS:
    createAndInitPage(PAGE_VOTERANDOM_MESSAGE_BOX);
    createAndInitPage(PAGE_AUTO_ENDING);
    createAndInitPage(PAGE_AUTO_ENDING2);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_APPROVE);
    createAndInitPage(PAGE_WFC_CONNECT);
    createAndInitPage(PAGE_WFC_DATA_STATEMENT);
    createAndInitPage(PAGE_WFC_DATA_ALLOW);
    createAndInitPage(PAGE_DISCONNECT_MGR);
    createAndInitPage(PAGE_DISCONNECT_ERROR);
    createAndInitPage(PAGE_GLOBE);
    createAndInitPage(PAGE_COMPETITION_GHOST_SCATTER_PLOT);
    createAndInitPage(PAGE_AA);
    createAndInitPage(PAGE_MKCHANNEL_TOP_MENU);
    createAndInitPage(PAGE_AE);
    createAndInitPage(PAGE_AF);
    createAndInitPage(PAGE_B0);
    break;
  case SECTION_GHOST_RACE_WITH_DATA:
    createAndInitPage(PAGE_START_RACE);
    createAndInitPage(PAGE_MESSAGE_BOX_TRANSPARENT);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_CHARACTER_SELECT);
    createAndInitPage(PAGE_KART_SELECT);
    createAndInitPage(PAGE_DRIFT_SELECT);
    createAndInitPage(PAGE_MODEL_RENDERER);
    createAndInitPage(PAGE_GHOST_RACE_EXPLANATION);
    createAndInitPage(PAGE_GHOST_RACE_MGR);
    createAndInitPage(PAGE_GHOST_RACE_INFO);
    break;
  case SECTION_GHOST_RACE_WITHOUT_DATA:
    createAndInitPage(PAGE_START_RACE);
    createAndInitPage(PAGE_MESSAGE_BOX_TRANSPARENT);
    createAndInitPage(PAGE_VOTERANDOM_MESSAGE_BOX);
    createAndInitPage(PAGE_AUTO_ENDING2);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_APPROVE);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_CHARACTER_SELECT);
    createAndInitPage(PAGE_KART_SELECT);
    createAndInitPage(PAGE_DRIFT_SELECT);
    createAndInitPage(PAGE_MODEL_RENDERER);
    createAndInitPage(PAGE_WFC_CONNECT);
    createAndInitPage(PAGE_WFC_DATA_STATEMENT);
    createAndInitPage(PAGE_WFC_DATA_ALLOW);
    createAndInitPage(PAGE_DISCONNECT_MGR);
    createAndInitPage(PAGE_DISCONNECT_ERROR);
    createAndInitPage(PAGE_GHOST_RACE_EXPLANATION);
    createAndInitPage(PAGE_GHOST_RACE_MGR);
    createAndInitPage(PAGE_GHOST_RACE_INFO);
    break;
  case SECTION_GHOST_RACE_NEXT_RACE:
    createAndInitPage(PAGE_START_RACE);
    createAndInitPage(PAGE_MESSAGE_BOX_TRANSPARENT);
    createAndInitPage(PAGE_VOTERANDOM_MESSAGE_BOX);
    createAndInitPage(PAGE_AUTO_ENDING2);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_APPROVE);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_CHARACTER_SELECT);
    createAndInitPage(PAGE_KART_SELECT);
    createAndInitPage(PAGE_DRIFT_SELECT);
    createAndInitPage(PAGE_MODEL_RENDERER);
    createAndInitPage(PAGE_WFC_CONNECT);
    createAndInitPage(PAGE_WFC_DATA_STATEMENT);
    createAndInitPage(PAGE_WFC_DATA_ALLOW);
    createAndInitPage(PAGE_DISCONNECT_MGR);
    createAndInitPage(PAGE_DISCONNECT_ERROR);
    createAndInitPage(PAGE_GHOST_RACE_MGR);
    createAndInitPage(PAGE_GHOST_RACE_INFO);
    break;
  case SECTION_DOWNLOADED_GHOST_DATA:
    createAndInitPage(PAGE_MESSAGE_BOX_TRANSPARENT);
    createAndInitPage(PAGE_AUTO_ENDING);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_GHOST_MANAGER);
    createAndInitPage(PAGE_RESIDES_BEHIND_0x4F_LOADS_0xB4);
    createAndInitPage(PAGE_MKCHANNEL_DLD_GHOST_LIST);
    createAndInitPage(PAGE_MKCHANNEL_ERASE_GHOST);
    break;
  case SECTION_FRIENDS_LIST_1:
    createAndInitPage(PAGE_AUTO_ENDING_TRANSPARENT);
    createAndInitPage(PAGE_MESSAGE_BOX_TRANSPARENT);
    createAndInitPage(PAGE_VOTERANDOM_MESSAGE_BOX);
    createAndInitPage(PAGE_AUTO_ENDING);
    createAndInitPage(PAGE_AUTO_ENDING2);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_APPROVE);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_CHARACTER_SELECT);
    createAndInitPage(PAGE_KART_SELECT);
    createAndInitPage(PAGE_DRIFT_SELECT);
    createAndInitPage(PAGE_BATTLE_KART_SELECT);
    createAndInitPage(PAGE_MODEL_RENDERER);
    createAndInitPage(PAGE_WFC_CONNECT);
    createAndInitPage(PAGE_WFC_DATA_STATEMENT);
    createAndInitPage(PAGE_WFC_DATA_ALLOW);
    createAndInitPage(PAGE_WFC_DISCONNECT);
    createAndInitPage(PAGE_DISCONNECT_MGR);
    createAndInitPage(PAGE_DISCONNECT_ERROR);
    createAndInitPage(PAGE_MKCHANNEL_FRIENDS_MENU);
    createAndInitPage(PAGE_GLOBE_SEARCH);
    createAndInitPage(PAGE_GLOBE);
    createAndInitPage(PAGE_FRIEND_LIST);
    createAndInitPage(PAGE_FRIEND_INFO);
    createAndInitPage(PAGE_FRIEND_REMOVE);
    createAndInitPage(PAGE_FRIEND_REMOVING);
    createAndInitPage(PAGE_FRIEND_ROOM_WAITING);
    createAndInitPage(PAGE_FRIEND_ROOM_MANAGER);
    createAndInitPage(PAGE_FRIEND_ROOM);
    createAndInitPage(PAGE_FRIEND_ROOM_MESSAGES);
    createAndInitPage(PAGE_REGISTERING_FRIEND);
    createAndInitPage(PAGE_REGISTER_FRIEND);
    createAndInitPage(PAGE_GHOST_MANAGER);
    break;
  case SECTION_FRIENDS_LIST_2:
    createAndInitPage(PAGE_AUTO_ENDING_TRANSPARENT);
    createAndInitPage(PAGE_MESSAGE_BOX_TRANSPARENT);
    createAndInitPage(PAGE_VOTERANDOM_MESSAGE_BOX);
    createAndInitPage(PAGE_AUTO_ENDING);
    createAndInitPage(PAGE_AUTO_ENDING2);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_APPROVE);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_CHARACTER_SELECT);
    createAndInitPage(PAGE_KART_SELECT);
    createAndInitPage(PAGE_DRIFT_SELECT);
    createAndInitPage(PAGE_BATTLE_KART_SELECT);
    createAndInitPage(PAGE_MODEL_RENDERER);
    createAndInitPage(PAGE_WFC_CONNECT);
    createAndInitPage(PAGE_WFC_DATA_STATEMENT);
    createAndInitPage(PAGE_WFC_DATA_ALLOW);
    createAndInitPage(PAGE_WFC_DISCONNECT);
    createAndInitPage(PAGE_DISCONNECT_MGR);
    createAndInitPage(PAGE_DISCONNECT_ERROR);
    createAndInitPage(PAGE_MKCHANNEL_FRIENDS_MENU);
    createAndInitPage(PAGE_GLOBE_SEARCH);
    createAndInitPage(PAGE_GLOBE);
    createAndInitPage(PAGE_FRIEND_LIST);
    createAndInitPage(PAGE_FRIEND_INFO);
    createAndInitPage(PAGE_FRIEND_REMOVE);
    createAndInitPage(PAGE_FRIEND_REMOVING);
    createAndInitPage(PAGE_FRIEND_JOIN_MGR);
    createAndInitPage(PAGE_FRIEND_ROOM_WAITING);
    createAndInitPage(PAGE_FRIEND_ROOM_MANAGER);
    createAndInitPage(PAGE_FRIEND_ROOM);
    createAndInitPage(PAGE_FRIEND_ROOM_MESSAGES);
    createAndInitPage(PAGE_REGISTERING_FRIEND);
    createAndInitPage(PAGE_REGISTER_FRIEND);
    createAndInitPage(PAGE_GHOST_MANAGER);
    break;
  case SECTION_TOURNAMENT_2:
    createAndInitPage(PAGE_START_RACE);
    createAndInitPage(PAGE_MESSAGE_BOX_TRANSPARENT);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_CHARACTER_SELECT);
    createAndInitPage(PAGE_KART_SELECT);
    createAndInitPage(PAGE_DRIFT_SELECT);
    createAndInitPage(PAGE_MODEL_RENDERER);
    createAndInitPage(PAGE_B7);
    createAndInitPage(PAGE_B8);
    createAndInitPage(PAGE_BB);
    break;
  case SECTION_TOURNAMENT_CHANGE_CHARA:
    createAndInitPage(PAGE_START_RACE);
    createAndInitPage(PAGE_MESSAGE_BOX_TRANSPARENT);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_CHARACTER_SELECT);
    createAndInitPage(PAGE_KART_SELECT);
    createAndInitPage(PAGE_DRIFT_SELECT);
    createAndInitPage(PAGE_MODEL_RENDERER);
    createAndInitPage(PAGE_B7);
    createAndInitPage(PAGE_B8);
    createAndInitPage(PAGE_BB);
    break;
  case SECTION_TOURNAMENT_SUBMIT_RECORD:
    createAndInitPage(PAGE_VOTERANDOM_MESSAGE_BOX);
    createAndInitPage(PAGE_AUTO_ENDING);
    createAndInitPage(PAGE_AUTO_ENDING2);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_WFC_CONNECT);
    createAndInitPage(PAGE_WFC_DATA_STATEMENT);
    createAndInitPage(PAGE_WFC_DATA_ALLOW);
    createAndInitPage(PAGE_DISCONNECT_MGR);
    createAndInitPage(PAGE_DISCONNECT_ERROR);
    createAndInitPage(PAGE_B9);
    break;
  case SECTION_TOURNAMENT_WHEEL_ONLY:
    createAndInitPage(PAGE_MENU_BG);
    createAndInitPage(PAGE_COMPETITION_FOR_WHEEL_ONLY);
    break;
  case SECTION_TOURNAMENT_WHEEL_ONLY_BOSSES:
    createAndInitPage(PAGE_MENU_BG);
    createAndInitPage(PAGE_COMPETITION_FOR_WHEEL_ONLY);
    break;
  case SECTION_INVITE_FRIENDS_MSG_BOARD:
    createAndInitPage(PAGE_AUTO_ENDING);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_APPROVE);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_BD);
    createAndInitPage(PAGE_BE);
    createAndInitPage(PAGE_MESSAGE_BOARD_INVITATION);
    break;
  case SECTION_DOWNLOAD_LATEST_DATA:
    createAndInitPage(PAGE_AUTO_ENDING2);
    createAndInitPage(PAGE_MESSAGEBOX);
    createAndInitPage(PAGE_APPROVE);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_BC);
    break;
  case SECTION_OPTIONS:
    createAndInitPage(PAGE_MESSAGE_BOX_TRANSPARENT);
    createAndInitPage(PAGE_VOTERANDOM_MESSAGE_BOX);
    createAndInitPage(PAGE_OPTIONS_BG);
    createAndInitPage(PAGE_OPTIONS);
    createAndInitPage(PAGE_WIFI_OPTIONS);
    createAndInitPage(PAGE_OPTION_EXPLANATION);
    createAndInitPage(PAGE_OPTIONS_2CHOICES);
    createAndInitPage(PAGE_OPTIONS_3CHOICES);
    createAndInitPage(PAGE_REGION_OPTIONS);
    createAndInitPage(PAGE_MASTER_OPTIONS);
    createAndInitPage(PAGE_LARGE_INFO_BOX_WITH_SPINNER);
    createAndInitPage(PAGE_OPTIONS_MESSAGEBOX);
    createAndInitPage(PAGE_INFO_BOX_WITH_OK_PROMPT);
    createAndInitPage(PAGE_MKCHANNEL_EXPLANATION);
    createAndInitPage(PAGE_ADD_MKCHANNEL_PROMPT);
    createAndInitPage(PAGE_DRAWS_BENEATH_SECTION_OPTIONS);
    break;
  case SECTION_INSTALL_CHANNEL:
    createAndInitPage(PAGE_OPTIONS_BG);
    createAndInitPage(PAGE_MKCHANNEL_EXPLANATION);
    createAndInitPage(PAGE_ADD_MKCHANNEL_PROMPT);
    createAndInitPage(PAGE_DRAWS_BENEATH_SECTION_OPTIONS);
    break;
  case SECTION_CHOOSE_REGION:
    createAndInitPage(PAGE_OPTIONS_BG);
    createAndInitPage(PAGE_REGION_OPTIONS);
    createAndInitPage(PAGE_DRAWS_BENEATH_SECTION_OPTIONS);
    break;
  case SECTION_JOIN_MESSAGE_SERVICE:
    createAndInitPage(PAGE_VOTERANDOM_MESSAGE_BOX);
    createAndInitPage(PAGE_OPTIONS_BG);
    createAndInitPage(PAGE_OPTION_EXPLANATION);
    createAndInitPage(PAGE_OPTIONS_2CHOICES);
    createAndInitPage(PAGE_MASTER_OPTIONS);
    createAndInitPage(PAGE_LARGE_INFO_BOX_WITH_SPINNER);
    createAndInitPage(PAGE_OPTIONS_MESSAGEBOX);
    createAndInitPage(PAGE_INFO_BOX_WITH_OK_PROMPT);
    createAndInitPage(PAGE_DRAWS_BENEATH_SECTION_OPTIONS);
    break;
  case SECTION_MSG_UNLOCK_ORANGE1:
    createAndInitPage(PAGE_MENU_BG);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_MODEL_RENDERER);
    createAndInitPage(PAGE_UNLOCK);
    break;
  case SECTION_MSG_UNLOCK_ORANGE2:
    createAndInitPage(PAGE_MENU_BG);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_MODEL_RENDERER);
    createAndInitPage(PAGE_UNLOCK);
    break;
  case SECTION_MSG_UNLOCK_BLUE:
    createAndInitPage(PAGE_MENU_BG);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_MODEL_RENDERER);
    createAndInitPage(PAGE_UNLOCK);
    break;
  case SECTION_MSG_UNLOCK_YELLOW:
    createAndInitPage(PAGE_MENU_BG);
    createAndInitPage(PAGE_TOP_MENU_OVERLAY);
    createAndInitPage(PAGE_MODEL_RENDERER);
    createAndInitPage(PAGE_UNLOCK);
    break;
  case SECTION_BROKEN_MISSION_MODE:
    createAndInitPage(PAGE_MISSION_LEVEL_SELECT_UNUSED);
    createAndInitPage(PAGE_MISSION_SELECT_SUB);
    createAndInitPage(PAGE_MISSION_INFORMATION_PROMPT);
    createAndInitPage(PAGE_DRIFT_SELECT_WITH_ONE_OPTION);
    createAndInitPage(PAGE_MISSION_TUTORIAL);
    break;
  default:
    return;
  }
}

void Section::addInitialLayers(SectionId sectionId) {
  switch (sectionId) {
  case SECTION_TEST_6:
    addPageLayer(PAGE_EMPTY);
    break;
  case SECTION_TEST_7:
    addPageLayer(PAGE_EMPTY);
    break;
  case SECTION_TEST_8:
    addPageLayer(PAGE_EMPTY);
    break;
  case SECTION_TEST_9:
    addPageLayer(PAGE_EMPTY);
    break;
  case SECTION_TEST_A:
    addPageLayer(PAGE_EMPTY);
    break;
  case SECTION_TEST_B:
    addPageLayer(PAGE_EMPTY);
    break;
  case SECTION_TEST_C:
    addPageLayer(PAGE_EMPTY);
    break;
  case SECTION_TEST_D:
    addPageLayer(PAGE_EMPTY);
    break;
  case SECTION_TEST_E:
    addPageLayer(PAGE_EMPTY);
    break;
  case SECTION_TEST_F:
    addPageLayer(PAGE_EMPTY);
    break;
  case SECTION_CREATE_NEW_SAVE:
    addPageLayer(PAGE_OPTIONS_BG);
    addPageLayer(PAGE_CORRUPT_SAVE_MGR);
    break;
  case SECTION_CORRUPT_SAVE:
    addPageLayer(PAGE_OPTIONS_BG);
    addPageLayer(PAGE_CORRUPT_SAVE_MGR);
    break;
  case SECTION_COUNTRY_CHANGED:
    addPageLayer(PAGE_OPTIONS_BG);
    addPageLayer(PAGE_CORRUPT_SAVE_MGR);
    break;
  case SECTION_GAME_CANNOT_BE_SAVED:
    addPageLayer(PAGE_OPTIONS_BG);
    addPageLayer(PAGE_CANNOT_SAVE);
    break;
  case SECTION_CANNOT_ACCESS_SYSTEM_MEMORY:
    addPageLayer(PAGE_OPTIONS_BG);
    addPageLayer(PAGE_SYSTEM_MEMORY_CORRUPT);
    break;
  case SECTION_CANNOT_ACCESS_MII_DATA:
    addPageLayer(PAGE_OPTIONS_BG);
    addPageLayer(PAGE_MII_DATA_CORRUPT);
    break;
  case SECTION_ESRB_NOTICE:
    addPageLayer(PAGE_ESRB_NOTICE);
    break;
  case SECTION_RECOMMEND_60HZ_1:
    addPageLayer(PAGE_HZ60_SUGGESTION);
    break;
  case SECTION_RECOMMEND_60HZ_2:
    addPageLayer(PAGE_HZ60_SUGGESTION);
    break;
  case SECTION_GP_INTRO:
    addPageLayer(PAGE_GP_INTRO);
    break;
  case SECTION_VS_RACE_INTRO:
    addPageLayer(PAGE_VS_INTRO);
    break;
  case SECTION_BALLOON_BATTLE_INTRO:
    addPageLayer(PAGE_BATTLE_INTRO);
    break;
  case SECTION_MISSION_BOSS_INTRO:
    addPageLayer(PAGE_MISSION_INTRO);
    break;
  case SECTION_COMPETITON_BOSS_INTRO:
    addPageLayer(PAGE_TOURNAMENTP_INTRO);
    break;
  case SECTION_GP:
    addPageLayer(PAGE_WIPE);
    addPageLayer(PAGE_GP_HUD);
    break;
  case SECTION_TT:
    addPageLayer(PAGE_GHOST_MANAGER);
    addPageLayer(PAGE_WIPE);
    addPageLayer(PAGE_TT_HUD);
    break;
  case SECTION_P1VS:
    addPageLayer(PAGE_WIPE);
    addPageLayer(PAGE_P1VS_HUD);
    break;
  case SECTION_P2VS:
    addPageLayer(PAGE_WIPE);
    addPageLayer(PAGE_P2VS_HUD);
    break;
  case SECTION_P3VS:
    addPageLayer(PAGE_WIPE);
    addPageLayer(PAGE_P3VS_HUD);
    break;
  case SECTION_P4VS:
    addPageLayer(PAGE_WIPE);
    addPageLayer(PAGE_P4VS_HUD);
    break;
  case SECTION_P1TEAM_VS:
    addPageLayer(PAGE_WIPE);
    addPageLayer(PAGE_P1VS_HUD);
    break;
  case SECTION_P2TEAM_VS:
    addPageLayer(PAGE_WIPE);
    addPageLayer(PAGE_P2VS_HUD);
    break;
  case SECTION_P3TEAM_VS:
    addPageLayer(PAGE_WIPE);
    addPageLayer(PAGE_P3VS_HUD);
    break;
  case SECTION_P4TEAM_VS:
    addPageLayer(PAGE_WIPE);
    addPageLayer(PAGE_P4VS_HUD);
    break;
  case SECTION_P1BATTLE:
    addPageLayer(PAGE_WIPE);
    addPageLayer(PAGE_P1BATTLE_HUD);
    break;
  case SECTION_P2BATTLE:
    addPageLayer(PAGE_WIPE);
    addPageLayer(PAGE_P2BATTLE_HUD);
    break;
  case SECTION_P3BATTLE:
    addPageLayer(PAGE_WIPE);
    addPageLayer(PAGE_P3BATTLE_HUD);
    break;
  case SECTION_P4BATTLE:
    addPageLayer(PAGE_WIPE);
    addPageLayer(PAGE_P4BATTLE_HUD);
    break;
  case SECTION_MISSION_MODE:
    addPageLayer(PAGE_WIPE);
    addPageLayer(PAGE_MISSION_TOURNAMENT_HUD);
    break;
  case SECTION_TOURNAMENT:
    addPageLayer(PAGE_WIPE);
    addPageLayer(PAGE_MISSION_TOURNAMENT_HUD);
    break;
  case SECTION_GP_REPLAY:
    addPageLayer(PAGE_WIPE);
    addPageLayer(PAGE_GP_REPLAY_HUD);
    break;
  case SECTION_TT_REPLAY:
    addPageLayer(PAGE_GHOST_MANAGER);
    addPageLayer(PAGE_WIPE);
    addPageLayer(PAGE_GHOST_RACE_HUD);
    break;
  case SECTION_GHOST_RACE_1:
    addPageLayer(PAGE_WIPE);
    addPageLayer(PAGE_TT_HUD);
    break;
  case SECTION_GHOST_RACE_2:
    addPageLayer(PAGE_WIPE);
    addPageLayer(PAGE_DISCONNECT_MGR);
    addPageLayer(PAGE_TT_HUD);
    break;
  case SECTION_WATCH_GHOST_FROM_CHANNEL:
    addPageLayer(PAGE_GHOST_MANAGER);
    addPageLayer(PAGE_WIPE);
    addPageLayer(PAGE_GHOST_RACE_HUD);
    break;
  case SECTION_WATCH_GHOST_FROM_DOWNLOADS:
    addPageLayer(PAGE_GHOST_MANAGER);
    addPageLayer(PAGE_WIPE);
    addPageLayer(PAGE_GHOST_RACE_HUD);
    break;
  case SECTION_WATCH_GHOST_FROM_MENU:
    addPageLayer(PAGE_GHOST_MANAGER);
    addPageLayer(PAGE_WIPE);
    addPageLayer(PAGE_GHOST_RACE_HUD);
    break;
  case SECTION_GP_AWARD:
    addPageLayer(PAGE_AWARD_FADE);
    break;
  case SECTION_VS_RACE_AWARD:
    addPageLayer(PAGE_AWARD_FADE);
    break;
  case SECTION_AWARD_37:
    addPageLayer(PAGE_AWARD_FADE);
    break;
  case SECTION_AWARD_38:
    addPageLayer(PAGE_AWARD_FADE);
    break;
  case SECTION_ENDING_NORMAL_A:
    addPageLayer(PAGE_STAFF_ROLL);
    break;
  case SECTION_ENDING_TRUE_A:
    addPageLayer(PAGE_STAFF_ROLL);
    break;
  case SECTION_ENDING_NORMAL_B:
    addPageLayer(PAGE_ENDING_MOVIE);
    addPageLayer(PAGE_STAFF_ROLL);
    break;
  case SECTION_ENDING_TRUE_B:
    addPageLayer(PAGE_ENDING_MOVIE);
    addPageLayer(PAGE_STAFF_ROLL);
    break;
  case SECTION_CONGRATULATIONS:
    addPageLayer(PAGE_MODEL_RENDERER);
    addPageLayer(PAGE_CONGRATS_AFTER_CREDITS);
    break;
  case SECTION_CONGRATULATIONS_COMPLETE:
    addPageLayer(PAGE_MODEL_RENDERER);
    addPageLayer(PAGE_CONGRATS_AFTER_CREDITS);
    break;
  case SECTION_MAIN_MENU_FROM_BOOT:
    addPageLayer(PAGE_BEHIND_MAIN_MENU);
    addPageLayer(PAGE_BLURRY_TITLE);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_TITLE);
    break;
  case SECTION_MAIN_MENU_FROM_RESET:
    addPageLayer(PAGE_BEHIND_MAIN_MENU);
    addPageLayer(PAGE_BLURRY_TITLE);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_TITLE);
    break;
  case SECTION_MAIN_MENU_FROM_MENU:
    addPageLayer(PAGE_BEHIND_MAIN_MENU);
    addPageLayer(PAGE_BLURRY_TITLE);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_MAIN_MENU);
    break;
  case SECTION_MAIN_MENU_FROM_NEW_LICENSE:
    addPageLayer(PAGE_BEHIND_MAIN_MENU);
    addPageLayer(PAGE_BLURRY_TITLE);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_LICENSE_SELECT);
    break;
  case SECTION_MAIN_MENU_FROM_LICENSE:
    addPageLayer(PAGE_BEHIND_MAIN_MENU);
    addPageLayer(PAGE_BLURRY_TITLE);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_LICENSE_SELECT);
    break;
  case SECTION_DEMO:
    addPageLayer(PAGE_WIPE);
    addPageLayer(PAGE_BLINKING_PRESS_A);
    break;
  case SECTION_MII_SELECT_1:
    addPageLayer(PAGE_OPTIONS_BG);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_MII_SELECT);
    break;
  case SECTION_MII_SELECT_2:
    addPageLayer(PAGE_OPTIONS_BG);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_MII_SELECT);
    break;
  case SECTION_LICENSE_SETTINGS_MENU:
    addPageLayer(PAGE_OPTIONS_BG);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_LICENSE_SETTINGS);
    break;
  case SECTION_SINGLE_P_FROM_MENU:
    addPageLayer(PAGE_BACKMODEL);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_GHOST_MANAGER);
    addPageLayer(PAGE_MODEL_RENDERER);
    addPageLayer(PAGE_SINGLE_PLAYER_MENU);
    break;
  case SECTION_SINGLE_P_TT_CHANGE_CHARA:
    addPageLayer(PAGE_BACKMODEL);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_GHOST_MANAGER);
    addPageLayer(PAGE_MODEL_RENDERER);
    addPageLayer(PAGE_CHARACTER_SELECT);
    break;
  case SECTION_SINGLE_P_TT_CHANGE_COURSE:
    addPageLayer(PAGE_BACKMODEL);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_GHOST_MANAGER);
    addPageLayer(PAGE_MODEL_RENDERER);
    addPageLayer(PAGE_CUP_SELECT);
    break;
  case SECTION_SINGLE_P_VS_NEXT_RACE:
    addPageLayer(PAGE_BACKMODEL);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_GHOST_MANAGER);
    addPageLayer(PAGE_MODEL_RENDERER);
    addPageLayer(PAGE_CUP_SELECT);
    break;
  case SECTION_SINGLE_P_BT_NEXT_BATTLE:
    addPageLayer(PAGE_BACKMODEL);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_GHOST_MANAGER);
    addPageLayer(PAGE_MODEL_RENDERER);
    addPageLayer(PAGE_BATTLE_CUP_SELECT);
    break;
  case SECTION_SINGLE_P_MR_CHOOSE_MISSION:
    addPageLayer(PAGE_BACKMODEL);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_GHOST_MANAGER);
    addPageLayer(PAGE_MODEL_RENDERER);
    break;
  case SECTION_SINGLE_P_CHAN_RACE_GHOST:
    addPageLayer(PAGE_BACKMODEL);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_GHOST_MANAGER);
    addPageLayer(PAGE_MODEL_RENDERER);
    addPageLayer(PAGE_CHARACTER_SELECT);
    break;
  case SECTION_SINGLE_P_LB_RACE_GHOST:
    addPageLayer(PAGE_BACKMODEL);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_GHOST_MANAGER);
    addPageLayer(PAGE_MODEL_RENDERER);
    addPageLayer(PAGE_CHARACTER_SELECT);
    break;
  case SECTION_SINGLE_P_LIST_RACE_GHOST:
    addPageLayer(PAGE_BACKMODEL);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_GHOST_MANAGER);
    addPageLayer(PAGE_MODEL_RENDERER);
    addPageLayer(PAGE_CHARACTER_SELECT);
    break;
  case SECTION_SEND_GHOST_TO_FRIEND:
    addPageLayer(PAGE_BACKMODEL);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_GHOST_MANAGER);
    addPageLayer(PAGE_B6);
    break;
  case SECTION_RACE_GHOST_FROM_CHAN_BOOT:
    addPageLayer(PAGE_BACKMODEL);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_GHOST_MANAGER);
    addPageLayer(PAGE_B1);
    break;
  case SECTION_WATCH_REPLAY_FROM_CHAN_BOOT:
    addPageLayer(PAGE_BACKMODEL);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_GHOST_MANAGER);
    addPageLayer(PAGE_B1);
    break;
  case SECTION_LOCAL_MULTIPLAYER:
    addPageLayer(PAGE_BACKMODEL);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_MODEL_RENDERER);
    addPageLayer(PAGE_REGISTERED_PADS);
    break;
  case SECTION_P1_WIFI:
    addPageLayer(PAGE_DISCONNECT_MGR);
    addPageLayer(PAGE_GHOST_MANAGER);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_GLOBE);
    addPageLayer(PAGE_MODEL_RENDERER);
    addPageLayer(PAGE_WFC_CONNECT);
    break;
  case SECTION_P1_WIFI_FROM_FROOM_RACE:
    addPageLayer(PAGE_DISCONNECT_MGR);
    addPageLayer(PAGE_GHOST_MANAGER);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_GLOBE);
    addPageLayer(PAGE_MODEL_RENDERER);
    addPageLayer(PAGE_FRIEND_ROOM_WAITING);
    break;
  case SECTION_P1_WIFI_FROM_FIND_FRIEND:
    addPageLayer(PAGE_DISCONNECT_MGR);
    addPageLayer(PAGE_GHOST_MANAGER);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_GLOBE);
    addPageLayer(PAGE_MODEL_RENDERER);
    addPageLayer(PAGE_FRIEND_LIST);
    break;
  case SECTION_P1_WIFI_VS_VOTING:
    addPageLayer(PAGE_DISCONNECT_MGR);
    addPageLayer(PAGE_BACKMODEL);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_MODEL_RENDERER);
    addPageLayer(PAGE_SELECT_STAGE_MGR);
    break;
  case SECTION_P1_WIFI_BATTLE_VOTING:
    addPageLayer(PAGE_DISCONNECT_MGR);
    addPageLayer(PAGE_BACKMODEL);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_MODEL_RENDERER);
    addPageLayer(PAGE_SELECT_STAGE_MGR);
    break;
  case SECTION_P2_WIFI_SELECT_MII:
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_REGISTERED_PADS);
    break;
  case SECTION_P2_WIFI:
    addPageLayer(PAGE_DISCONNECT_MGR);
    addPageLayer(PAGE_GHOST_MANAGER);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_GLOBE);
    addPageLayer(PAGE_MODEL_RENDERER);
    addPageLayer(PAGE_WFC_CONNECT);
    break;
  case SECTION_P2_WIFI_FROM_FROOM_RACE:
    addPageLayer(PAGE_DISCONNECT_MGR);
    addPageLayer(PAGE_GHOST_MANAGER);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_GLOBE);
    addPageLayer(PAGE_MODEL_RENDERER);
    addPageLayer(PAGE_FRIEND_ROOM_WAITING);
    break;
  case SECTION_P2_WIFI_FROM_FIND_FRIEND:
    addPageLayer(PAGE_DISCONNECT_MGR);
    addPageLayer(PAGE_GHOST_MANAGER);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_GLOBE);
    addPageLayer(PAGE_MODEL_RENDERER);
    addPageLayer(PAGE_FRIEND_LIST);
    break;
  case SECTION_P2_WIFI_VS_VOTING:
    addPageLayer(PAGE_DISCONNECT_MGR);
    addPageLayer(PAGE_BACKMODEL);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_MODEL_RENDERER);
    addPageLayer(PAGE_SELECT_STAGE_MGR);
    break;
  case SECTION_P2_WIFI_BATTLE_VOTING:
    addPageLayer(PAGE_DISCONNECT_MGR);
    addPageLayer(PAGE_BACKMODEL);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_MODEL_RENDERER);
    addPageLayer(PAGE_SELECT_STAGE_MGR);
    break;
  case SECTION_P1_WIFI_FROOM_VS_VOTING:
    addPageLayer(PAGE_DISCONNECT_MGR);
    addPageLayer(PAGE_BACKMODEL);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_MODEL_RENDERER);
    addPageLayer(PAGE_SELECT_STAGE_MGR);
    break;
  case SECTION_P1_WIFI_FROOM_TEAMVS_VOTING:
    addPageLayer(PAGE_DISCONNECT_MGR);
    addPageLayer(PAGE_BACKMODEL);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_MODEL_RENDERER);
    addPageLayer(PAGE_SELECT_STAGE_MGR);
    break;
  case SECTION_P1_WIFI_FROOM_BALLOON_VOTING:
    addPageLayer(PAGE_DISCONNECT_MGR);
    addPageLayer(PAGE_BACKMODEL);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_MODEL_RENDERER);
    addPageLayer(PAGE_SELECT_STAGE_MGR);
    break;
  case SECTION_P1_WIFI_FROOM_COIN_VOTING:
    addPageLayer(PAGE_DISCONNECT_MGR);
    addPageLayer(PAGE_BACKMODEL);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_MODEL_RENDERER);
    addPageLayer(PAGE_SELECT_STAGE_MGR);
    break;
  case SECTION_P2_WIFI_FROOM_VS_VOTING:
    addPageLayer(PAGE_DISCONNECT_MGR);
    addPageLayer(PAGE_BACKMODEL);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_MODEL_RENDERER);
    addPageLayer(PAGE_SELECT_STAGE_MGR);
    break;
  case SECTION_P2_WIFI_FROOM_TEAMVS_VOTING:
    addPageLayer(PAGE_DISCONNECT_MGR);
    addPageLayer(PAGE_BACKMODEL);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_MODEL_RENDERER);
    addPageLayer(PAGE_SELECT_STAGE_MGR);
    break;
  case SECTION_P2_WIFI_FROOM_BALLOON_VOTING:
    addPageLayer(PAGE_DISCONNECT_MGR);
    addPageLayer(PAGE_BACKMODEL);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_MODEL_RENDERER);
    addPageLayer(PAGE_SELECT_STAGE_MGR);
    break;
  case SECTION_P2_WIFI_FROOM_COIN_VOTING:
    addPageLayer(PAGE_DISCONNECT_MGR);
    addPageLayer(PAGE_BACKMODEL);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_MODEL_RENDERER);
    addPageLayer(PAGE_SELECT_STAGE_MGR);
    break;
  case SECTION_P1_WIFI_VS:
    addPageLayer(PAGE_DISCONNECT_MGR);
    addPageLayer(PAGE_DISABLEHOMEMENU);
    addPageLayer(PAGE_WIPE);
    addPageLayer(PAGE_WIFI_VS_HUD);
    break;
  case SECTION_P2_WIFI_VS:
    addPageLayer(PAGE_DISCONNECT_MGR);
    addPageLayer(PAGE_DISABLEHOMEMENU);
    addPageLayer(PAGE_WIPE);
    addPageLayer(PAGE_P2WIFI_VS_HUD);
    break;
  case SECTION_P1_WIFI_VS_LIVEVIEW:
    addPageLayer(PAGE_DISCONNECT_MGR);
    addPageLayer(PAGE_DISABLEHOMEMENU);
    addPageLayer(PAGE_WIPE);
    addPageLayer(PAGE_LIVE_VIEW_WAITING);
    break;
  case SECTION_P2_WIFI_VS_LIVEVIEW:
    addPageLayer(PAGE_DISCONNECT_MGR);
    addPageLayer(PAGE_DISABLEHOMEMENU);
    addPageLayer(PAGE_WIPE);
    addPageLayer(PAGE_LIVE_VIEW_WAITING);
    break;
  case SECTION_P1_WIFI_BT:
    addPageLayer(PAGE_DISCONNECT_MGR);
    addPageLayer(PAGE_DISABLEHOMEMENU);
    addPageLayer(PAGE_WIPE);
    addPageLayer(PAGE_P1BATTLE_HUD);
    break;
  case SECTION_P2_WIFI_BT:
    addPageLayer(PAGE_DISCONNECT_MGR);
    addPageLayer(PAGE_DISABLEHOMEMENU);
    addPageLayer(PAGE_WIPE);
    addPageLayer(PAGE_P2BATTLE_HUD);
    break;
  case SECTION_P1_WIFI_BT_LIVEVIEW:
    addPageLayer(PAGE_DISCONNECT_MGR);
    addPageLayer(PAGE_DISABLEHOMEMENU);
    addPageLayer(PAGE_WIPE);
    addPageLayer(PAGE_LIVE_VIEW_WAITING);
    break;
  case SECTION_P2_WIFI_BT_LIVEVIEW:
    addPageLayer(PAGE_DISCONNECT_MGR);
    addPageLayer(PAGE_DISABLEHOMEMENU);
    addPageLayer(PAGE_WIPE);
    addPageLayer(PAGE_LIVE_VIEW_WAITING);
    break;
  case SECTION_P1_WIFI_FRIEND_VS:
    addPageLayer(PAGE_DISCONNECT_MGR);
    addPageLayer(PAGE_DISABLEHOMEMENU);
    addPageLayer(PAGE_WIPE);
    addPageLayer(PAGE_WIFI_FRIENDVS_HUD);
    break;
  case SECTION_P1_WIFI_FRIEND_TEAMVS:
    addPageLayer(PAGE_DISCONNECT_MGR);
    addPageLayer(PAGE_DISABLEHOMEMENU);
    addPageLayer(PAGE_WIPE);
    addPageLayer(PAGE_WIFI_FRIENDVS_HUD);
    break;
  case SECTION_P1_WIFI_FRIEND_BALLOON:
    addPageLayer(PAGE_DISCONNECT_MGR);
    addPageLayer(PAGE_DISABLEHOMEMENU);
    addPageLayer(PAGE_WIPE);
    addPageLayer(PAGE_P1BATTLE_HUD);
    break;
  case SECTION_P1_WIFI_FRIEND_COIN:
    addPageLayer(PAGE_DISCONNECT_MGR);
    addPageLayer(PAGE_DISABLEHOMEMENU);
    addPageLayer(PAGE_WIPE);
    addPageLayer(PAGE_P1BATTLE_HUD);
    break;
  case SECTION_P2_WIFI_FRIEND_VS:
    addPageLayer(PAGE_DISCONNECT_MGR);
    addPageLayer(PAGE_DISABLEHOMEMENU);
    addPageLayer(PAGE_WIPE);
    addPageLayer(PAGE_WIFI_FRIENDTEAMVS_HUD);
    break;
  case SECTION_P2_WIFI_FRIEND_TEAMVS:
    addPageLayer(PAGE_DISCONNECT_MGR);
    addPageLayer(PAGE_DISABLEHOMEMENU);
    addPageLayer(PAGE_WIPE);
    addPageLayer(PAGE_WIFI_FRIENDTEAMVS_HUD);
    break;
  case SECTION_P2_WIFI_FRIEND_BALLOON:
    addPageLayer(PAGE_DISCONNECT_MGR);
    addPageLayer(PAGE_DISABLEHOMEMENU);
    addPageLayer(PAGE_WIPE);
    addPageLayer(PAGE_P2BATTLE_HUD);
    break;
  case SECTION_P2_WIFI_FRIEND_COIN:
    addPageLayer(PAGE_DISCONNECT_MGR);
    addPageLayer(PAGE_DISABLEHOMEMENU);
    addPageLayer(PAGE_WIPE);
    addPageLayer(PAGE_P2BATTLE_HUD);
    break;
  case SECTION_WIFI_DISCONNECT_ERROR:
    addPageLayer(PAGE_OPTIONS_BG);
    addPageLayer(PAGE_DISCONNECT_ERROR);
    break;
  case SECTION_WIFI_DISCONNECT_GENERAL:
    addPageLayer(PAGE_OPTIONS_BG);
    addPageLayer(PAGE_DISCONNECT_ERROR);
    break;
  case SECTION_CHANNEL_FROM_MENU:
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_MKCHANNEL);
    break;
  case SECTION_CHANNEL_FROM_CHECK_RANKINGS:
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_CHANNEL_RANKING_CHOICE);
    break;
  case SECTION_CHANNEL_FROM_DOWNLOADS:
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_CHANNEL_GHOST_CHOICE);
    break;
  case SECTION_TIME_TRIAL_LEADERBOARDS:
    addPageLayer(PAGE_DISCONNECT_MGR);
    addPageLayer(PAGE_GHOST_MANAGER);
    addPageLayer(PAGE_AA);
    addPageLayer(PAGE_MKCHANNEL_TOP_MENU);
    addPageLayer(PAGE_GLOBE);
    addPageLayer(PAGE_COURSE_RANKING_GRAPH);
    break;
  case SECTION_TOURNAMENT_LEADERBOARDS:
    addPageLayer(PAGE_DISCONNECT_MGR);
    addPageLayer(PAGE_AA);
    addPageLayer(PAGE_MKCHANNEL_TOP_MENU);
    addPageLayer(PAGE_GLOBE);
    addPageLayer(PAGE_B0);
    break;
  case SECTION_GHOST_RACE_WITH_DATA:
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_MODEL_RENDERER);
    addPageLayer(PAGE_GHOST_RACE_EXPLANATION);
    break;
  case SECTION_GHOST_RACE_WITHOUT_DATA:
    addPageLayer(PAGE_DISCONNECT_MGR);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_MODEL_RENDERER);
    addPageLayer(PAGE_GHOST_RACE_EXPLANATION);
    break;
  case SECTION_GHOST_RACE_NEXT_RACE:
    addPageLayer(PAGE_DISCONNECT_MGR);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_MODEL_RENDERER);
    addPageLayer(PAGE_WFC_CONNECT);
    break;
  case SECTION_DOWNLOADED_GHOST_DATA:
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_GHOST_MANAGER);
    addPageLayer(PAGE_RESIDES_BEHIND_0x4F_LOADS_0xB4);
    break;
  case SECTION_FRIENDS_LIST_1:
    addPageLayer(PAGE_DISCONNECT_MGR);
    addPageLayer(PAGE_GHOST_MANAGER);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_GLOBE);
    addPageLayer(PAGE_MODEL_RENDERER);
    addPageLayer(PAGE_WFC_CONNECT);
    break;
  case SECTION_FRIENDS_LIST_2:
    addPageLayer(PAGE_DISCONNECT_MGR);
    addPageLayer(PAGE_GHOST_MANAGER);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_GLOBE);
    addPageLayer(PAGE_MODEL_RENDERER);
    addPageLayer(PAGE_WFC_CONNECT);
    break;
  case SECTION_TOURNAMENT_2:
    addPageLayer(PAGE_BB);
    addPageLayer(PAGE_MODEL_RENDERER);
    addPageLayer(PAGE_B8);
    break;
  case SECTION_TOURNAMENT_CHANGE_CHARA:
    addPageLayer(PAGE_BB);
    addPageLayer(PAGE_MODEL_RENDERER);
    addPageLayer(PAGE_B7);
    break;
  case SECTION_TOURNAMENT_SUBMIT_RECORD:
    addPageLayer(PAGE_DISCONNECT_MGR);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_WFC_CONNECT);
    break;
  case SECTION_TOURNAMENT_WHEEL_ONLY:
    addPageLayer(PAGE_MENU_BG);
    addPageLayer(PAGE_COMPETITION_FOR_WHEEL_ONLY);
    break;
  case SECTION_TOURNAMENT_WHEEL_ONLY_BOSSES:
    addPageLayer(PAGE_MENU_BG);
    addPageLayer(PAGE_COMPETITION_FOR_WHEEL_ONLY);
    break;
  case SECTION_INVITE_FRIENDS_MSG_BOARD:
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_BD);
    break;
  case SECTION_DOWNLOAD_LATEST_DATA:
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_BC);
    break;
  case SECTION_OPTIONS:
    addPageLayer(PAGE_OPTIONS_BG);
    addPageLayer(PAGE_DRAWS_BENEATH_SECTION_OPTIONS);
    addPageLayer(PAGE_OPTIONS);
    break;
  case SECTION_INSTALL_CHANNEL:
    addPageLayer(PAGE_OPTIONS_BG);
    addPageLayer(PAGE_DRAWS_BENEATH_SECTION_OPTIONS);
    addPageLayer(PAGE_MKCHANNEL_EXPLANATION);
    break;
  case SECTION_CHOOSE_REGION:
    addPageLayer(PAGE_OPTIONS_BG);
    addPageLayer(PAGE_DRAWS_BENEATH_SECTION_OPTIONS);
    addPageLayer(PAGE_REGION_OPTIONS);
    break;
  case SECTION_JOIN_MESSAGE_SERVICE:
    addPageLayer(PAGE_OPTIONS_BG);
    addPageLayer(PAGE_DRAWS_BENEATH_SECTION_OPTIONS);
    addPageLayer(PAGE_MASTER_OPTIONS);
    break;
  case SECTION_MSG_UNLOCK_ORANGE1:
    addPageLayer(PAGE_MODEL_RENDERER);
    addPageLayer(PAGE_MENU_BG);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_UNLOCK);
    break;
  case SECTION_MSG_UNLOCK_ORANGE2:
    addPageLayer(PAGE_MODEL_RENDERER);
    addPageLayer(PAGE_MENU_BG);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_UNLOCK);
    break;
  case SECTION_MSG_UNLOCK_BLUE:
    addPageLayer(PAGE_MODEL_RENDERER);
    addPageLayer(PAGE_MENU_BG);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_UNLOCK);
    break;
  case SECTION_MSG_UNLOCK_YELLOW:
    addPageLayer(PAGE_MODEL_RENDERER);
    addPageLayer(PAGE_MENU_BG);
    addPageLayer(PAGE_TOP_MENU_OVERLAY);
    addPageLayer(PAGE_UNLOCK);
  }
}

SceneId Section::getSceneId(SectionId sectionId) {
  switch (sectionId) {
  case SECTION_POWER_OFF_WII:
  case 0x1:
  case SECTION_ID_INSTALL_CHANNEL:
  case 0x3:
  case SECTION_RETURN_TO_WIIMENU_1:
  case SECTION_RETURN_TO_WIIMENU_2:
    return SCENE_ID_FS_BOOTUP;
  case SECTION_TEST_6:
  case SECTION_TEST_7:
    return static_cast<SceneId>(3);
  case SECTION_TEST_8:
    return static_cast<SceneId>(6);
  case SECTION_TEST_9:
    return static_cast<SceneId>(7);
  case SECTION_TEST_A:
    return static_cast<SceneId>(8);
  case SECTION_TEST_B:
    return static_cast<SceneId>(9);
  case SECTION_TEST_C:
    return static_cast<SceneId>(10);
  case SECTION_TEST_D:
    return SCENE_ID_RACE;
  case SECTION_TEST_E:
    return static_cast<SceneId>(11);
  case SECTION_TEST_F:
    return SCENE_ID_RACE;
  case SECTION_CREATE_NEW_SAVE:
  case SECTION_CORRUPT_SAVE:
  case SECTION_COUNTRY_CHANGED:
  case SECTION_GAME_CANNOT_BE_SAVED:
  case SECTION_CANNOT_ACCESS_SYSTEM_MEMORY:
  case SECTION_CANNOT_ACCESS_MII_DATA:
  case SECTION_ESRB_NOTICE:
  case SECTION_RECOMMEND_60HZ_1:
  case SECTION_RECOMMEND_60HZ_2:
    return SCENE_ID_MENU;
  case SECTION_GP_INTRO:
  case SECTION_VS_RACE_INTRO:
  case SECTION_BALLOON_BATTLE_INTRO:
  case SECTION_MISSION_BOSS_INTRO:
  case SECTION_COMPETITON_BOSS_INTRO:
  case SECTION_GP:
  case SECTION_TT:
  case SECTION_P1VS:
  case SECTION_P2VS:
  case SECTION_P3VS:
  case SECTION_P4VS:
  case SECTION_P1TEAM_VS:
  case SECTION_P2TEAM_VS:
  case SECTION_P3TEAM_VS:
  case SECTION_P4TEAM_VS:
  case SECTION_P1BATTLE:
  case SECTION_P2BATTLE:
  case SECTION_P3BATTLE:
  case SECTION_P4BATTLE:
  case SECTION_MISSION_MODE:
  case SECTION_TOURNAMENT:
  case SECTION_GP_REPLAY:
  case SECTION_TT_REPLAY:
  case SECTION_GHOST_RACE_1:
  case SECTION_GHOST_RACE_2:
  case SECTION_WATCH_GHOST_FROM_CHANNEL:
  case SECTION_WATCH_GHOST_FROM_DOWNLOADS:
  case SECTION_WATCH_GHOST_FROM_MENU:
  case SECTION_GP_AWARD:
  case SECTION_VS_RACE_AWARD:
  case SECTION_AWARD_37:
  case SECTION_AWARD_38:
  case SECTION_ENDING_NORMAL_A:
  case SECTION_ENDING_TRUE_A:
    return SCENE_ID_RACE;
  case SECTION_ENDING_NORMAL_B:
  case SECTION_ENDING_TRUE_B:
  case SECTION_CONGRATULATIONS:
  case SECTION_CONGRATULATIONS_COMPLETE:
  case SECTION_MAIN_MENU_FROM_BOOT:
  case SECTION_MAIN_MENU_FROM_RESET:
  case SECTION_MAIN_MENU_FROM_MENU:
  case SECTION_MAIN_MENU_FROM_NEW_LICENSE:
  case SECTION_MAIN_MENU_FROM_LICENSE:
    return SCENE_ID_MENU;
  case SECTION_DEMO:
    return SCENE_ID_RACE;
  case SECTION_MII_SELECT_1:
  case SECTION_MII_SELECT_2:
  case SECTION_LICENSE_SETTINGS_MENU:
  case SECTION_SINGLE_P_FROM_MENU:
  case SECTION_SINGLE_P_TT_CHANGE_CHARA:
  case SECTION_SINGLE_P_TT_CHANGE_COURSE:
  case SECTION_SINGLE_P_VS_NEXT_RACE:
  case SECTION_SINGLE_P_BT_NEXT_BATTLE:
  case SECTION_SINGLE_P_MR_CHOOSE_MISSION:
  case SECTION_SINGLE_P_CHAN_RACE_GHOST:
  case SECTION_SINGLE_P_LB_RACE_GHOST:
  case SECTION_SINGLE_P_LIST_RACE_GHOST:
  case SECTION_SEND_GHOST_TO_FRIEND:
  case SECTION_RACE_GHOST_FROM_CHAN_BOOT:
  case SECTION_WATCH_REPLAY_FROM_CHAN_BOOT:
  case SECTION_LOCAL_MULTIPLAYER:
    return SCENE_ID_MENU;
  case SECTION_P1_WIFI:
  case SECTION_P1_WIFI_FROM_FROOM_RACE:
  case SECTION_P1_WIFI_FROM_FIND_FRIEND:
    return SCENE_ID_GLOBE;
  case SECTION_P1_WIFI_VS_VOTING:
  case SECTION_P1_WIFI_BATTLE_VOTING:
    return SCENE_ID_MENU;
  case SECTION_P2_WIFI_SELECT_MII:
  case SECTION_P2_WIFI:
  case SECTION_P2_WIFI_FROM_FROOM_RACE:
  case SECTION_P2_WIFI_FROM_FIND_FRIEND:
    return SCENE_ID_GLOBE;
  case SECTION_P2_WIFI_VS_VOTING:
  case SECTION_P2_WIFI_BATTLE_VOTING:
  case SECTION_P1_WIFI_FROOM_VS_VOTING:
  case SECTION_P1_WIFI_FROOM_TEAMVS_VOTING:
  case SECTION_P1_WIFI_FROOM_BALLOON_VOTING:
  case SECTION_P1_WIFI_FROOM_COIN_VOTING:
  case SECTION_P2_WIFI_FROOM_VS_VOTING:
  case SECTION_P2_WIFI_FROOM_TEAMVS_VOTING:
  case SECTION_P2_WIFI_FROOM_BALLOON_VOTING:
  case SECTION_P2_WIFI_FROOM_COIN_VOTING:
    return SCENE_ID_MENU;
  case SECTION_P1_WIFI_VS:
  case SECTION_P2_WIFI_VS:
  case SECTION_P1_WIFI_VS_LIVEVIEW:
  case SECTION_P2_WIFI_VS_LIVEVIEW:
  case SECTION_P1_WIFI_BT:
  case SECTION_P2_WIFI_BT:
  case SECTION_P1_WIFI_BT_LIVEVIEW:
  case SECTION_P2_WIFI_BT_LIVEVIEW:
  case SECTION_P1_WIFI_FRIEND_VS:
  case SECTION_P1_WIFI_FRIEND_TEAMVS:
  case SECTION_P1_WIFI_FRIEND_BALLOON:
  case SECTION_P1_WIFI_FRIEND_COIN:
  case SECTION_P2_WIFI_FRIEND_VS:
  case SECTION_P2_WIFI_FRIEND_TEAMVS:
  case SECTION_P2_WIFI_FRIEND_BALLOON:
  case SECTION_P2_WIFI_FRIEND_COIN:
    return SCENE_ID_RACE;
  case SECTION_WIFI_DISCONNECT_ERROR:
  case SECTION_WIFI_DISCONNECT_GENERAL:
    return SCENE_ID_MENU;
  case SECTION_CHANNEL_FROM_MENU:
  case SECTION_CHANNEL_FROM_CHECK_RANKINGS:
  case SECTION_CHANNEL_FROM_DOWNLOADS:
  case SECTION_TIME_TRIAL_LEADERBOARDS:
  case SECTION_TOURNAMENT_LEADERBOARDS:
  case SECTION_GHOST_RACE_WITH_DATA:
  case SECTION_GHOST_RACE_WITHOUT_DATA:
  case SECTION_GHOST_RACE_NEXT_RACE:
  case SECTION_DOWNLOADED_GHOST_DATA:
  case SECTION_FRIENDS_LIST_1:
  case SECTION_FRIENDS_LIST_2:
  case SECTION_TOURNAMENT_2:
  case SECTION_TOURNAMENT_CHANGE_CHARA:
  case SECTION_TOURNAMENT_SUBMIT_RECORD:
    return SCENE_ID_GLOBE;
  case SECTION_TOURNAMENT_WHEEL_ONLY:
  case SECTION_TOURNAMENT_WHEEL_ONLY_BOSSES:
    return SCENE_ID_MENU;
  case SECTION_INVITE_FRIENDS_MSG_BOARD:
  case SECTION_DOWNLOAD_LATEST_DATA:
    return SCENE_ID_GLOBE;
  case SECTION_OPTIONS:
  case SECTION_INSTALL_CHANNEL:
  case SECTION_CHOOSE_REGION:
  case SECTION_JOIN_MESSAGE_SERVICE:
  case SECTION_MSG_UNLOCK_ORANGE1:
  case SECTION_MSG_UNLOCK_ORANGE2:
  case SECTION_MSG_UNLOCK_BLUE:
  case SECTION_MSG_UNLOCK_YELLOW:
  case SECTION_BROKEN_MISSION_MODE:
    return SCENE_ID_MENU;
  default:
    return SCENE_ID_MENU;
  }
}

const char* Section::getArchiveName(SectionId sectionId) {
  switch (sectionId) {
  case SECTION_POWER_OFF_WII:
  case 0x1:
  case SECTION_ID_INSTALL_CHANNEL:
  case 0x3:
  case SECTION_RETURN_TO_WIIMENU_1:
  case SECTION_RETURN_TO_WIIMENU_2:
    return "";
  case SECTION_TEST_6:
  case SECTION_TEST_7:
  case SECTION_TEST_8:
  case SECTION_TEST_9:
  case SECTION_TEST_A:
  case SECTION_TEST_B:
  case SECTION_TEST_C:
  case SECTION_TEST_D:
  case SECTION_TEST_E:
  case SECTION_TEST_F:
    return "/Scene/UI/Test";
  case SECTION_CREATE_NEW_SAVE:
  case SECTION_CORRUPT_SAVE:
  case SECTION_COUNTRY_CHANGED:
  case SECTION_GAME_CANNOT_BE_SAVED:
  case SECTION_CANNOT_ACCESS_SYSTEM_MEMORY:
    return "/Scene/UI/MenuOther";
  case SECTION_CANNOT_ACCESS_MII_DATA:
  case SECTION_ESRB_NOTICE:
    return "/Scene/UI/Channel";
  case SECTION_RECOMMEND_60HZ_1:
  case SECTION_RECOMMEND_60HZ_2:
    return "/Scene/UI/MenuOther";
  case SECTION_GP_INTRO:
  case SECTION_VS_RACE_INTRO:
  case SECTION_BALLOON_BATTLE_INTRO:
  case SECTION_MISSION_BOSS_INTRO:
  case SECTION_COMPETITON_BOSS_INTRO:
  case SECTION_GP:
  case SECTION_TT:
  case SECTION_P1VS:
  case SECTION_P2VS:
  case SECTION_P3VS:
  case SECTION_P4VS:
  case SECTION_P1TEAM_VS:
  case SECTION_P2TEAM_VS:
  case SECTION_P3TEAM_VS:
  case SECTION_P4TEAM_VS:
  case SECTION_P1BATTLE:
  case SECTION_P2BATTLE:
  case SECTION_P3BATTLE:
  case SECTION_P4BATTLE:
  case SECTION_MISSION_MODE:
  case SECTION_TOURNAMENT:
  case SECTION_GP_REPLAY:
  case SECTION_TT_REPLAY:
  case SECTION_GHOST_RACE_1:
  case SECTION_GHOST_RACE_2:
  case SECTION_WATCH_GHOST_FROM_CHANNEL:
  case SECTION_WATCH_GHOST_FROM_DOWNLOADS:
  case SECTION_WATCH_GHOST_FROM_MENU:
    return "/Scene/UI/Race";
  case SECTION_GP_AWARD:
  case SECTION_VS_RACE_AWARD:
  case SECTION_AWARD_37:
  case SECTION_AWARD_38:
    return "/Scene/UI/Award";
  case SECTION_ENDING_NORMAL_A:
  case SECTION_ENDING_TRUE_A:
  case SECTION_ENDING_NORMAL_B:
  case SECTION_ENDING_TRUE_B:
  case SECTION_CONGRATULATIONS:
  case SECTION_CONGRATULATIONS_COMPLETE:
    return "/Scene/UI/MenuOther";
  case SECTION_MAIN_MENU_FROM_BOOT:
  case SECTION_MAIN_MENU_FROM_RESET:
  case SECTION_MAIN_MENU_FROM_MENU:
  case SECTION_MAIN_MENU_FROM_NEW_LICENSE:
  case SECTION_MAIN_MENU_FROM_LICENSE:
    return "/Scene/UI/Title";
  case SECTION_DEMO:
    return "/Scene/UI/Race";
  case SECTION_MII_SELECT_1:
  case SECTION_MII_SELECT_2:
  case SECTION_LICENSE_SETTINGS_MENU:
    return "/Scene/UI/MenuOther";
  case SECTION_SINGLE_P_FROM_MENU:
  case SECTION_SINGLE_P_TT_CHANGE_CHARA:
  case SECTION_SINGLE_P_TT_CHANGE_COURSE:
  case SECTION_SINGLE_P_VS_NEXT_RACE:
  case SECTION_SINGLE_P_BT_NEXT_BATTLE:
  case SECTION_SINGLE_P_MR_CHOOSE_MISSION:
  case SECTION_SINGLE_P_CHAN_RACE_GHOST:
  case SECTION_SINGLE_P_LB_RACE_GHOST:
  case SECTION_SINGLE_P_LIST_RACE_GHOST:
  case SECTION_SEND_GHOST_TO_FRIEND:
  case SECTION_RACE_GHOST_FROM_CHAN_BOOT:
  case SECTION_WATCH_REPLAY_FROM_CHAN_BOOT:
    return "/Scene/UI/MenuSingle";
  case SECTION_LOCAL_MULTIPLAYER:
    return "/Scene/UI/MenuMulti";
  case SECTION_P1_WIFI:
  case SECTION_P1_WIFI_FROM_FROOM_RACE:
  case SECTION_P1_WIFI_FROM_FIND_FRIEND:
    return "/Scene/UI/Globe";
  case SECTION_P1_WIFI_VS_VOTING:
  case SECTION_P1_WIFI_BATTLE_VOTING:
    return "/Scene/UI/MenuSingle";
  case SECTION_P2_WIFI_SELECT_MII:
    return "/Scene/UI/MenuMulti";
  case SECTION_P2_WIFI:
  case SECTION_P2_WIFI_FROM_FROOM_RACE:
  case SECTION_P2_WIFI_FROM_FIND_FRIEND:
    return "/Scene/UI/Globe";
  case SECTION_P2_WIFI_VS_VOTING:
  case SECTION_P2_WIFI_BATTLE_VOTING:
    return "/Scene/UI/MenuMulti";
  case SECTION_P1_WIFI_FROOM_VS_VOTING:
  case SECTION_P1_WIFI_FROOM_TEAMVS_VOTING:
  case SECTION_P1_WIFI_FROOM_BALLOON_VOTING:
  case SECTION_P1_WIFI_FROOM_COIN_VOTING:
    return "/Scene/UI/MenuSingle";
  case SECTION_P2_WIFI_FROOM_VS_VOTING:
  case SECTION_P2_WIFI_FROOM_TEAMVS_VOTING:
  case SECTION_P2_WIFI_FROOM_BALLOON_VOTING:
  case SECTION_P2_WIFI_FROOM_COIN_VOTING:
    return "/Scene/UI/MenuMulti";
  case SECTION_P1_WIFI_VS:
  case SECTION_P2_WIFI_VS:
  case SECTION_P1_WIFI_VS_LIVEVIEW:
  case SECTION_P2_WIFI_VS_LIVEVIEW:
  case SECTION_P1_WIFI_BT:
  case SECTION_P2_WIFI_BT:
  case SECTION_P1_WIFI_BT_LIVEVIEW:
  case SECTION_P2_WIFI_BT_LIVEVIEW:
  case SECTION_P1_WIFI_FRIEND_VS:
  case SECTION_P1_WIFI_FRIEND_TEAMVS:
  case SECTION_P1_WIFI_FRIEND_BALLOON:
  case SECTION_P1_WIFI_FRIEND_COIN:
  case SECTION_P2_WIFI_FRIEND_VS:
  case SECTION_P2_WIFI_FRIEND_TEAMVS:
  case SECTION_P2_WIFI_FRIEND_BALLOON:
  case SECTION_P2_WIFI_FRIEND_COIN:
    return "/Scene/UI/Race";
  case SECTION_WIFI_DISCONNECT_ERROR:
  case SECTION_WIFI_DISCONNECT_GENERAL:
    return "/Scene/UI/MenuOther";
  case SECTION_CHANNEL_FROM_MENU:
  case SECTION_CHANNEL_FROM_CHECK_RANKINGS:
  case SECTION_CHANNEL_FROM_DOWNLOADS:
  case SECTION_TIME_TRIAL_LEADERBOARDS:
  case SECTION_TOURNAMENT_LEADERBOARDS:
    return "/Scene/UI/Channel";
  case SECTION_GHOST_RACE_WITH_DATA:
  case SECTION_GHOST_RACE_WITHOUT_DATA:
  case SECTION_GHOST_RACE_NEXT_RACE:
    return "/Scene/UI/MenuSingle";
  case SECTION_DOWNLOADED_GHOST_DATA:
    return "/Scene/UI/Channel";
  case SECTION_FRIENDS_LIST_1:
  case SECTION_FRIENDS_LIST_2:
    return "/Scene/UI/Globe";
  case SECTION_TOURNAMENT_2:
  case SECTION_TOURNAMENT_CHANGE_CHARA:
    return "/Scene/UI/Event";
  case SECTION_TOURNAMENT_SUBMIT_RECORD:
    return "/Scene/UI/Channel";
  case SECTION_TOURNAMENT_WHEEL_ONLY:
  case SECTION_TOURNAMENT_WHEEL_ONLY_BOSSES:
    return "/Scene/UI/MenuOther";
  case SECTION_INVITE_FRIENDS_MSG_BOARD:
  case SECTION_DOWNLOAD_LATEST_DATA:
  case SECTION_OPTIONS:
  case SECTION_INSTALL_CHANNEL:
  case SECTION_CHOOSE_REGION:
  case SECTION_JOIN_MESSAGE_SERVICE:
    return "/Scene/UI/Channel";
  case SECTION_MSG_UNLOCK_ORANGE1:
  case SECTION_MSG_UNLOCK_ORANGE2:
  case SECTION_MSG_UNLOCK_BLUE:
  case SECTION_MSG_UNLOCK_YELLOW:
    return "/Scene/UI/Present";
  case SECTION_BROKEN_MISSION_MODE:
    return "/Scene/UI/MenuSingle";
  default:
    return nullptr;
  }
}

bool Section::hasBackModel(SectionId sectionId) {
  switch (sectionId) {
  case SECTION_POWER_OFF_WII:
  case 0x1:
  case SECTION_ID_INSTALL_CHANNEL:
  case 0x3:
  case SECTION_RETURN_TO_WIIMENU_1:
  case SECTION_RETURN_TO_WIIMENU_2:
  case SECTION_TEST_6:
  case SECTION_TEST_7:
  case SECTION_TEST_8:
  case SECTION_TEST_9:
  case SECTION_TEST_A:
  case SECTION_TEST_B:
  case SECTION_TEST_C:
  case SECTION_TEST_D:
  case SECTION_TEST_E:
  case SECTION_TEST_F:
    return false;
  case SECTION_CREATE_NEW_SAVE:
  case SECTION_CORRUPT_SAVE:
  case SECTION_COUNTRY_CHANGED:
  case SECTION_GAME_CANNOT_BE_SAVED:
  case SECTION_CANNOT_ACCESS_SYSTEM_MEMORY:
  case SECTION_CANNOT_ACCESS_MII_DATA:
  case SECTION_ESRB_NOTICE:
  case SECTION_RECOMMEND_60HZ_1:
  case SECTION_RECOMMEND_60HZ_2:
  case SECTION_GP_INTRO:
  case SECTION_VS_RACE_INTRO:
  case SECTION_BALLOON_BATTLE_INTRO:
  case SECTION_MISSION_BOSS_INTRO:
  case SECTION_COMPETITON_BOSS_INTRO:
  case SECTION_GP:
  case SECTION_TT:
  case SECTION_P1VS:
  case SECTION_P2VS:
  case SECTION_P3VS:
  case SECTION_P4VS:
  case SECTION_P1TEAM_VS:
  case SECTION_P2TEAM_VS:
  case SECTION_P3TEAM_VS:
  case SECTION_P4TEAM_VS:
  case SECTION_P1BATTLE:
  case SECTION_P2BATTLE:
  case SECTION_P3BATTLE:
  case SECTION_P4BATTLE:
  case SECTION_MISSION_MODE:
  case SECTION_TOURNAMENT:
  case SECTION_GP_REPLAY:
  case SECTION_TT_REPLAY:
  case SECTION_GHOST_RACE_1:
  case SECTION_GHOST_RACE_2:
  case SECTION_WATCH_GHOST_FROM_CHANNEL:
  case SECTION_WATCH_GHOST_FROM_DOWNLOADS:
  case SECTION_WATCH_GHOST_FROM_MENU:
  case SECTION_GP_AWARD:
  case SECTION_VS_RACE_AWARD:
  case SECTION_AWARD_37:
  case SECTION_AWARD_38:
  case SECTION_ENDING_NORMAL_A:
  case SECTION_ENDING_TRUE_A:
  case SECTION_ENDING_NORMAL_B:
  case SECTION_ENDING_TRUE_B:
  case SECTION_CONGRATULATIONS:
  case SECTION_CONGRATULATIONS_COMPLETE:
  case SECTION_MAIN_MENU_FROM_BOOT:
  case SECTION_MAIN_MENU_FROM_RESET:
  case SECTION_MAIN_MENU_FROM_MENU:
  case SECTION_MAIN_MENU_FROM_NEW_LICENSE:
  case SECTION_MAIN_MENU_FROM_LICENSE:
  case SECTION_DEMO:
  case SECTION_MII_SELECT_1:
  case SECTION_MII_SELECT_2:
  case SECTION_LICENSE_SETTINGS_MENU:
    return false;
  case SECTION_SINGLE_P_FROM_MENU:
  case SECTION_SINGLE_P_TT_CHANGE_CHARA:
  case SECTION_SINGLE_P_TT_CHANGE_COURSE:
  case SECTION_SINGLE_P_VS_NEXT_RACE:
  case SECTION_SINGLE_P_BT_NEXT_BATTLE:
  case SECTION_SINGLE_P_MR_CHOOSE_MISSION:
  case SECTION_SINGLE_P_CHAN_RACE_GHOST:
  case SECTION_SINGLE_P_LB_RACE_GHOST:
  case SECTION_SINGLE_P_LIST_RACE_GHOST:
  case SECTION_SEND_GHOST_TO_FRIEND:
  case SECTION_RACE_GHOST_FROM_CHAN_BOOT:
  case SECTION_WATCH_REPLAY_FROM_CHAN_BOOT:
  case SECTION_LOCAL_MULTIPLAYER:
    return true;
  case SECTION_P1_WIFI:
  case SECTION_P1_WIFI_FROM_FROOM_RACE:
  case SECTION_P1_WIFI_FROM_FIND_FRIEND:
    return false;
  case SECTION_P1_WIFI_VS_VOTING:
  case SECTION_P1_WIFI_BATTLE_VOTING:
    return true;
  case SECTION_P2_WIFI_SELECT_MII:
  case SECTION_P2_WIFI:
  case SECTION_P2_WIFI_FROM_FROOM_RACE:
  case SECTION_P2_WIFI_FROM_FIND_FRIEND:
    return false;
  case SECTION_P2_WIFI_VS_VOTING:
  case SECTION_P2_WIFI_BATTLE_VOTING:
  case SECTION_P1_WIFI_FROOM_VS_VOTING:
  case SECTION_P1_WIFI_FROOM_TEAMVS_VOTING:
  case SECTION_P1_WIFI_FROOM_BALLOON_VOTING:
  case SECTION_P1_WIFI_FROOM_COIN_VOTING:
  case SECTION_P2_WIFI_FROOM_VS_VOTING:
  case SECTION_P2_WIFI_FROOM_TEAMVS_VOTING:
  case SECTION_P2_WIFI_FROOM_BALLOON_VOTING:
  case SECTION_P2_WIFI_FROOM_COIN_VOTING:
    return true;
  case SECTION_P1_WIFI_VS:
  case SECTION_P2_WIFI_VS:
  case SECTION_P1_WIFI_VS_LIVEVIEW:
  case SECTION_P2_WIFI_VS_LIVEVIEW:
  case SECTION_P1_WIFI_BT:
  case SECTION_P2_WIFI_BT:
  case SECTION_P1_WIFI_BT_LIVEVIEW:
  case SECTION_P2_WIFI_BT_LIVEVIEW:
  case SECTION_P1_WIFI_FRIEND_VS:
  case SECTION_P1_WIFI_FRIEND_TEAMVS:
  case SECTION_P1_WIFI_FRIEND_BALLOON:
  case SECTION_P1_WIFI_FRIEND_COIN:
  case SECTION_P2_WIFI_FRIEND_VS:
  case SECTION_P2_WIFI_FRIEND_TEAMVS:
  case SECTION_P2_WIFI_FRIEND_BALLOON:
  case SECTION_P2_WIFI_FRIEND_COIN:
  case SECTION_WIFI_DISCONNECT_ERROR:
  case SECTION_WIFI_DISCONNECT_GENERAL:
  case SECTION_CHANNEL_FROM_MENU:
  case SECTION_CHANNEL_FROM_CHECK_RANKINGS:
  case SECTION_CHANNEL_FROM_DOWNLOADS:
  case SECTION_TIME_TRIAL_LEADERBOARDS:
  case SECTION_TOURNAMENT_LEADERBOARDS:
  case SECTION_GHOST_RACE_WITH_DATA:
  case SECTION_GHOST_RACE_WITHOUT_DATA:
  case SECTION_GHOST_RACE_NEXT_RACE:
  case SECTION_DOWNLOADED_GHOST_DATA:
  case SECTION_FRIENDS_LIST_1:
  case SECTION_FRIENDS_LIST_2:
  case SECTION_TOURNAMENT_2:
  case SECTION_TOURNAMENT_CHANGE_CHARA:
  case SECTION_TOURNAMENT_SUBMIT_RECORD:
  case SECTION_TOURNAMENT_WHEEL_ONLY:
  case SECTION_TOURNAMENT_WHEEL_ONLY_BOSSES:
  case SECTION_INVITE_FRIENDS_MSG_BOARD:
  case SECTION_DOWNLOAD_LATEST_DATA:
  case SECTION_OPTIONS:
  case SECTION_INSTALL_CHANNEL:
  case SECTION_CHOOSE_REGION:
  case SECTION_JOIN_MESSAGE_SERVICE:
  case SECTION_MSG_UNLOCK_ORANGE1:
  case SECTION_MSG_UNLOCK_ORANGE2:
  case SECTION_MSG_UNLOCK_BLUE:
  case SECTION_MSG_UNLOCK_YELLOW:
  case SECTION_BROKEN_MISSION_MODE:
    return false;
  default:
    return false;
  }
}

bool Section::hasDriverModel(SectionId sectionId) {
  switch (sectionId) {
  case SECTION_POWER_OFF_WII:
  case 0x1:
  case SECTION_ID_INSTALL_CHANNEL:
  case 0x3:
  case SECTION_RETURN_TO_WIIMENU_1:
  case SECTION_RETURN_TO_WIIMENU_2:
  case SECTION_TEST_6:
  case SECTION_TEST_7:
  case SECTION_TEST_8:
  case SECTION_TEST_9:
  case SECTION_TEST_A:
  case SECTION_TEST_B:
  case SECTION_TEST_C:
  case SECTION_TEST_D:
  case SECTION_TEST_E:
  case SECTION_TEST_F:
    return false;
  case SECTION_CREATE_NEW_SAVE:
  case SECTION_CORRUPT_SAVE:
  case SECTION_COUNTRY_CHANGED:
  case SECTION_GAME_CANNOT_BE_SAVED:
  case SECTION_CANNOT_ACCESS_SYSTEM_MEMORY:
  case SECTION_CANNOT_ACCESS_MII_DATA:
  case SECTION_ESRB_NOTICE:
  case SECTION_RECOMMEND_60HZ_1:
  case SECTION_RECOMMEND_60HZ_2:
  case SECTION_GP_INTRO:
  case SECTION_VS_RACE_INTRO:
  case SECTION_BALLOON_BATTLE_INTRO:
  case SECTION_MISSION_BOSS_INTRO:
  case SECTION_COMPETITON_BOSS_INTRO:
  case SECTION_GP:
  case SECTION_TT:
  case SECTION_P1VS:
  case SECTION_P2VS:
  case SECTION_P3VS:
  case SECTION_P4VS:
  case SECTION_P1TEAM_VS:
  case SECTION_P2TEAM_VS:
  case SECTION_P3TEAM_VS:
  case SECTION_P4TEAM_VS:
  case SECTION_P1BATTLE:
  case SECTION_P2BATTLE:
  case SECTION_P3BATTLE:
  case SECTION_P4BATTLE:
  case SECTION_MISSION_MODE:
  case SECTION_TOURNAMENT:
  case SECTION_GP_REPLAY:
  case SECTION_TT_REPLAY:
  case SECTION_GHOST_RACE_1:
  case SECTION_GHOST_RACE_2:
  case SECTION_WATCH_GHOST_FROM_CHANNEL:
  case SECTION_WATCH_GHOST_FROM_DOWNLOADS:
  case SECTION_WATCH_GHOST_FROM_MENU:
  case SECTION_GP_AWARD:
  case SECTION_VS_RACE_AWARD:
  case SECTION_AWARD_37:
  case SECTION_AWARD_38:
  case SECTION_ENDING_NORMAL_A:
  case SECTION_ENDING_TRUE_A:
  case SECTION_ENDING_NORMAL_B:
  case SECTION_ENDING_TRUE_B:
  case SECTION_CONGRATULATIONS:
  case SECTION_CONGRATULATIONS_COMPLETE:
  case SECTION_MAIN_MENU_FROM_BOOT:
  case SECTION_MAIN_MENU_FROM_RESET:
  case SECTION_MAIN_MENU_FROM_MENU:
  case SECTION_MAIN_MENU_FROM_NEW_LICENSE:
  case SECTION_MAIN_MENU_FROM_LICENSE:
  case SECTION_DEMO:
  case SECTION_MII_SELECT_1:
  case SECTION_MII_SELECT_2:
  case SECTION_LICENSE_SETTINGS_MENU:
    return false;
  case SECTION_SINGLE_P_FROM_MENU:
  case SECTION_SINGLE_P_TT_CHANGE_CHARA:
  case SECTION_SINGLE_P_TT_CHANGE_COURSE:
  case SECTION_SINGLE_P_VS_NEXT_RACE:
  case SECTION_SINGLE_P_BT_NEXT_BATTLE:
  case SECTION_SINGLE_P_MR_CHOOSE_MISSION:
  case SECTION_SINGLE_P_CHAN_RACE_GHOST:
  case SECTION_SINGLE_P_LB_RACE_GHOST:
  case SECTION_SINGLE_P_LIST_RACE_GHOST:
    return true;
  case SECTION_SEND_GHOST_TO_FRIEND:
  case SECTION_RACE_GHOST_FROM_CHAN_BOOT:
  case SECTION_WATCH_REPLAY_FROM_CHAN_BOOT:
    return false;
  case SECTION_LOCAL_MULTIPLAYER:
  case SECTION_P1_WIFI:
  case SECTION_P1_WIFI_FROM_FROOM_RACE:
  case SECTION_P1_WIFI_FROM_FIND_FRIEND:
  case SECTION_P1_WIFI_VS_VOTING:
  case SECTION_P1_WIFI_BATTLE_VOTING:
    return true;
  case SECTION_P2_WIFI_SELECT_MII:
    return false;
  case SECTION_P2_WIFI:
  case SECTION_P2_WIFI_FROM_FROOM_RACE:
  case SECTION_P2_WIFI_FROM_FIND_FRIEND:
  case SECTION_P2_WIFI_VS_VOTING:
  case SECTION_P2_WIFI_BATTLE_VOTING:
  case SECTION_P1_WIFI_FROOM_VS_VOTING:
  case SECTION_P1_WIFI_FROOM_TEAMVS_VOTING:
  case SECTION_P1_WIFI_FROOM_BALLOON_VOTING:
  case SECTION_P1_WIFI_FROOM_COIN_VOTING:
  case SECTION_P2_WIFI_FROOM_VS_VOTING:
  case SECTION_P2_WIFI_FROOM_TEAMVS_VOTING:
  case SECTION_P2_WIFI_FROOM_BALLOON_VOTING:
  case SECTION_P2_WIFI_FROOM_COIN_VOTING:
    return true;
  case SECTION_P1_WIFI_VS:
  case SECTION_P2_WIFI_VS:
  case SECTION_P1_WIFI_VS_LIVEVIEW:
  case SECTION_P2_WIFI_VS_LIVEVIEW:
  case SECTION_P1_WIFI_BT:
  case SECTION_P2_WIFI_BT:
  case SECTION_P1_WIFI_BT_LIVEVIEW:
  case SECTION_P2_WIFI_BT_LIVEVIEW:
  case SECTION_P1_WIFI_FRIEND_VS:
  case SECTION_P1_WIFI_FRIEND_TEAMVS:
  case SECTION_P1_WIFI_FRIEND_BALLOON:
  case SECTION_P1_WIFI_FRIEND_COIN:
  case SECTION_P2_WIFI_FRIEND_VS:
  case SECTION_P2_WIFI_FRIEND_TEAMVS:
  case SECTION_P2_WIFI_FRIEND_BALLOON:
  case SECTION_P2_WIFI_FRIEND_COIN:
  case SECTION_WIFI_DISCONNECT_ERROR:
  case SECTION_WIFI_DISCONNECT_GENERAL:
  case SECTION_CHANNEL_FROM_MENU:
  case SECTION_CHANNEL_FROM_CHECK_RANKINGS:
  case SECTION_CHANNEL_FROM_DOWNLOADS:
  case SECTION_TIME_TRIAL_LEADERBOARDS:
  case SECTION_TOURNAMENT_LEADERBOARDS:
    return false;
  case SECTION_GHOST_RACE_WITH_DATA:
  case SECTION_GHOST_RACE_WITHOUT_DATA:
  case SECTION_GHOST_RACE_NEXT_RACE:
    return true;
  case SECTION_DOWNLOADED_GHOST_DATA:
    return false;
  case SECTION_FRIENDS_LIST_1:
  case SECTION_FRIENDS_LIST_2:
  case SECTION_TOURNAMENT_2:
  case SECTION_TOURNAMENT_CHANGE_CHARA:
    return true;
  case SECTION_TOURNAMENT_SUBMIT_RECORD:
  case SECTION_TOURNAMENT_WHEEL_ONLY:
  case SECTION_TOURNAMENT_WHEEL_ONLY_BOSSES:
  case SECTION_INVITE_FRIENDS_MSG_BOARD:
  case SECTION_DOWNLOAD_LATEST_DATA:
  case SECTION_OPTIONS:
  case SECTION_INSTALL_CHANNEL:
  case SECTION_CHOOSE_REGION:
  case SECTION_JOIN_MESSAGE_SERVICE:
    return false;
  case SECTION_MSG_UNLOCK_ORANGE1:
  case SECTION_MSG_UNLOCK_ORANGE2:
  case SECTION_MSG_UNLOCK_BLUE:
  case SECTION_MSG_UNLOCK_YELLOW:
    return true;
  case SECTION_BROKEN_MISSION_MODE:
    return false;
  default:
    return false;
  }
}

const char* getPageName(PageId pageId) { return "(unknown page)"; }

const char* Section::getSectionName(SectionId sectionId) {
  return "(unknown section)";
}

s32 Section::func_80631c10(SectionId sectionId) {
  switch (sectionId) {
  case SECTION_POWER_OFF_WII:
  case 0x1:
  case SECTION_ID_INSTALL_CHANNEL:
  case 0x3:
  case SECTION_RETURN_TO_WIIMENU_1:
  case SECTION_RETURN_TO_WIIMENU_2:
  case SECTION_TEST_6:
  case SECTION_TEST_7:
  case SECTION_TEST_8:
  case SECTION_TEST_9:
  case SECTION_TEST_A:
  case SECTION_TEST_B:
  case SECTION_TEST_C:
  case SECTION_TEST_D:
  case SECTION_TEST_E:
  case SECTION_TEST_F:
    return 0;
  case SECTION_CREATE_NEW_SAVE:
  case SECTION_CORRUPT_SAVE:
  case SECTION_COUNTRY_CHANGED:
  case SECTION_GAME_CANNOT_BE_SAVED:
  case SECTION_CANNOT_ACCESS_SYSTEM_MEMORY:
  case SECTION_CANNOT_ACCESS_MII_DATA:
  case SECTION_ESRB_NOTICE:
  case SECTION_RECOMMEND_60HZ_1:
  case SECTION_RECOMMEND_60HZ_2:
  case SECTION_GP_INTRO:
  case SECTION_VS_RACE_INTRO:
  case SECTION_BALLOON_BATTLE_INTRO:
  case SECTION_MISSION_BOSS_INTRO:
  case SECTION_COMPETITON_BOSS_INTRO:
  case SECTION_GP:
  case SECTION_TT:
  case SECTION_P1VS:
  case SECTION_P2VS:
  case SECTION_P3VS:
  case SECTION_P4VS:
  case SECTION_P1TEAM_VS:
  case SECTION_P2TEAM_VS:
  case SECTION_P3TEAM_VS:
  case SECTION_P4TEAM_VS:
  case SECTION_P1BATTLE:
  case SECTION_P2BATTLE:
  case SECTION_P3BATTLE:
  case SECTION_P4BATTLE:
  case SECTION_MISSION_MODE:
  case SECTION_TOURNAMENT:
  case SECTION_GP_REPLAY:
  case SECTION_TT_REPLAY:
  case SECTION_GHOST_RACE_1:
  case SECTION_GHOST_RACE_2:
  case SECTION_WATCH_GHOST_FROM_CHANNEL:
  case SECTION_WATCH_GHOST_FROM_DOWNLOADS:
  case SECTION_WATCH_GHOST_FROM_MENU:
  case SECTION_GP_AWARD:
  case SECTION_VS_RACE_AWARD:
  case SECTION_AWARD_37:
  case SECTION_AWARD_38:
  case SECTION_ENDING_NORMAL_A:
  case SECTION_ENDING_TRUE_A:
  case SECTION_ENDING_NORMAL_B:
  case SECTION_ENDING_TRUE_B:
  case SECTION_CONGRATULATIONS:
  case SECTION_CONGRATULATIONS_COMPLETE:
  case SECTION_MAIN_MENU_FROM_BOOT:
  case SECTION_MAIN_MENU_FROM_RESET:
  case SECTION_MAIN_MENU_FROM_MENU:
  case SECTION_MAIN_MENU_FROM_NEW_LICENSE:
  case SECTION_MAIN_MENU_FROM_LICENSE:
  case SECTION_DEMO:
  case SECTION_MII_SELECT_1:
  case SECTION_MII_SELECT_2:
  case SECTION_LICENSE_SETTINGS_MENU:
  case SECTION_SINGLE_P_FROM_MENU:
  case SECTION_SINGLE_P_TT_CHANGE_CHARA:
  case SECTION_SINGLE_P_TT_CHANGE_COURSE:
  case SECTION_SINGLE_P_VS_NEXT_RACE:
  case SECTION_SINGLE_P_BT_NEXT_BATTLE:
  case SECTION_SINGLE_P_MR_CHOOSE_MISSION:
  case SECTION_SINGLE_P_CHAN_RACE_GHOST:
  case SECTION_SINGLE_P_LB_RACE_GHOST:
  case SECTION_SINGLE_P_LIST_RACE_GHOST:
  case SECTION_SEND_GHOST_TO_FRIEND:
  case SECTION_RACE_GHOST_FROM_CHAN_BOOT:
  case SECTION_WATCH_REPLAY_FROM_CHAN_BOOT:
  case SECTION_LOCAL_MULTIPLAYER:
  case SECTION_P1_WIFI:
  case SECTION_P1_WIFI_FROM_FROOM_RACE:
  case SECTION_P1_WIFI_FROM_FIND_FRIEND:
  case SECTION_P1_WIFI_VS_VOTING:
  case SECTION_P1_WIFI_BATTLE_VOTING:
  case SECTION_P2_WIFI_SELECT_MII:
  case SECTION_P2_WIFI:
  case SECTION_P2_WIFI_FROM_FROOM_RACE:
  case SECTION_P2_WIFI_FROM_FIND_FRIEND:
  case SECTION_P2_WIFI_VS_VOTING:
  case SECTION_P2_WIFI_BATTLE_VOTING:
  case SECTION_P1_WIFI_FROOM_VS_VOTING:
  case SECTION_P1_WIFI_FROOM_TEAMVS_VOTING:
  case SECTION_P1_WIFI_FROOM_BALLOON_VOTING:
  case SECTION_P1_WIFI_FROOM_COIN_VOTING:
  case SECTION_P2_WIFI_FROOM_VS_VOTING:
  case SECTION_P2_WIFI_FROOM_TEAMVS_VOTING:
  case SECTION_P2_WIFI_FROOM_BALLOON_VOTING:
  case SECTION_P2_WIFI_FROOM_COIN_VOTING:
  case SECTION_P1_WIFI_VS:
  case SECTION_P2_WIFI_VS:
  case SECTION_P1_WIFI_VS_LIVEVIEW:
  case SECTION_P2_WIFI_VS_LIVEVIEW:
  case SECTION_P1_WIFI_BT:
  case SECTION_P2_WIFI_BT:
  case SECTION_P1_WIFI_BT_LIVEVIEW:
  case SECTION_P2_WIFI_BT_LIVEVIEW:
  case SECTION_P1_WIFI_FRIEND_VS:
  case SECTION_P1_WIFI_FRIEND_TEAMVS:
  case SECTION_P1_WIFI_FRIEND_BALLOON:
  case SECTION_P1_WIFI_FRIEND_COIN:
  case SECTION_P2_WIFI_FRIEND_VS:
  case SECTION_P2_WIFI_FRIEND_TEAMVS:
  case SECTION_P2_WIFI_FRIEND_BALLOON:
  case SECTION_P2_WIFI_FRIEND_COIN:
  case SECTION_WIFI_DISCONNECT_ERROR:
  case SECTION_WIFI_DISCONNECT_GENERAL:
  case SECTION_CHANNEL_FROM_MENU:
  case SECTION_CHANNEL_FROM_CHECK_RANKINGS:
  case SECTION_CHANNEL_FROM_DOWNLOADS:
  case SECTION_TIME_TRIAL_LEADERBOARDS:
  case SECTION_TOURNAMENT_LEADERBOARDS:
  case SECTION_GHOST_RACE_WITH_DATA:
  case SECTION_GHOST_RACE_WITHOUT_DATA:
  case SECTION_GHOST_RACE_NEXT_RACE:
  case SECTION_DOWNLOADED_GHOST_DATA:
  case SECTION_FRIENDS_LIST_1:
  case SECTION_FRIENDS_LIST_2:
  case SECTION_TOURNAMENT_2:
  case SECTION_TOURNAMENT_CHANGE_CHARA:
  case SECTION_TOURNAMENT_SUBMIT_RECORD:
  case SECTION_TOURNAMENT_WHEEL_ONLY:
  case SECTION_TOURNAMENT_WHEEL_ONLY_BOSSES:
  case SECTION_INVITE_FRIENDS_MSG_BOARD:
  case SECTION_DOWNLOAD_LATEST_DATA:
  case SECTION_OPTIONS:
  case SECTION_INSTALL_CHANNEL:
  case SECTION_CHOOSE_REGION:
  case SECTION_JOIN_MESSAGE_SERVICE:
  case SECTION_MSG_UNLOCK_ORANGE1:
  case SECTION_MSG_UNLOCK_ORANGE2:
  case SECTION_MSG_UNLOCK_BLUE:
  case SECTION_MSG_UNLOCK_YELLOW:
  case SECTION_BROKEN_MISSION_MODE:
    return 1;
  case 0x95:
  case 0x96:
  case 0x97:
  case 0x98:
  case 0x99:
  case 0x9a:
  case 0x9b:
  case 0x9c:
  case 0x9d:
  case 0x9e:
  case 0x9f:
  case 0xa0:
  case 0xa1:
  case 0xa2:
  case 0xa3:
  case 0xa4:
  case 0xa5:
  case 0xa6:
  case 0xa7:
  case 0xa8:
  case 0xa9:
  case 0xaa:
  case 0xab:
  case 0xac:
    return 2;
  case 0xad:
  case 0xae:
  case 0xaf:
  case 0xb0:
  case 0xb1:
  case 0xb2:
    return 4;
  default:
    return -1;
  }
}

u32 Section::getSoundId(SectionId sectionId) {
  switch (sectionId) {
  case SECTION_POWER_OFF_WII:
  case 0x1:
  case SECTION_ID_INSTALL_CHANNEL:
  case 0x3:
  case SECTION_RETURN_TO_WIIMENU_1:
  case SECTION_RETURN_TO_WIIMENU_2:
  case SECTION_TEST_6:
  case SECTION_TEST_7:
  case SECTION_TEST_8:
  case SECTION_TEST_9:
  case SECTION_TEST_A:
  case SECTION_TEST_B:
  case SECTION_TEST_C:
  case SECTION_TEST_D:
  case SECTION_TEST_E:
    return -1;
  case SECTION_TEST_F:
    return 0xce;
  case SECTION_CREATE_NEW_SAVE:
  case SECTION_CORRUPT_SAVE:
  case SECTION_COUNTRY_CHANGED:
  case SECTION_GAME_CANNOT_BE_SAVED:
  case SECTION_CANNOT_ACCESS_SYSTEM_MEMORY:
  case SECTION_CANNOT_ACCESS_MII_DATA:
  case SECTION_ESRB_NOTICE:
  case SECTION_RECOMMEND_60HZ_1:
  case SECTION_RECOMMEND_60HZ_2:
    return -1;
  case SECTION_GP_INTRO:
  case SECTION_VS_RACE_INTRO:
    return 0x56;
  case SECTION_BALLOON_BATTLE_INTRO:
  case SECTION_MISSION_BOSS_INTRO:
  case SECTION_COMPETITON_BOSS_INTRO:
    return 0x57;
  case SECTION_GP:
    return 0x59;
  case SECTION_TT:
    return 0x5a;
  case SECTION_P1VS:
  case SECTION_P2VS:
  case SECTION_P3VS:
  case SECTION_P4VS:
  case SECTION_P1TEAM_VS:
  case SECTION_P2TEAM_VS:
  case SECTION_P3TEAM_VS:
  case SECTION_P4TEAM_VS:
    return 0x59;
  case SECTION_P1BATTLE:
  case SECTION_P2BATTLE:
  case SECTION_P3BATTLE:
  case SECTION_P4BATTLE:
  case SECTION_MISSION_MODE:
  case SECTION_TOURNAMENT:
    return 0x5a;
  case SECTION_GP_REPLAY:
    return 0x59;
  case SECTION_TT_REPLAY:
  case SECTION_GHOST_RACE_1:
  case SECTION_GHOST_RACE_2:
    return 0x5a;
  case SECTION_WATCH_GHOST_FROM_CHANNEL:
  case SECTION_WATCH_GHOST_FROM_DOWNLOADS:
  case SECTION_WATCH_GHOST_FROM_MENU:
    return 0xcf;
  case SECTION_GP_AWARD:
  case SECTION_VS_RACE_AWARD:
  case SECTION_AWARD_37:
  case SECTION_AWARD_38:
    return -1;
  case SECTION_ENDING_NORMAL_A:
  case SECTION_ENDING_TRUE_A:
    return 0xce;
  case SECTION_ENDING_NORMAL_B:
  case SECTION_ENDING_TRUE_B:
  case SECTION_CONGRATULATIONS:
  case SECTION_CONGRATULATIONS_COMPLETE:
    return -1;
  case SECTION_MAIN_MENU_FROM_BOOT:
  case SECTION_MAIN_MENU_FROM_RESET:
  case SECTION_MAIN_MENU_FROM_MENU:
  case SECTION_MAIN_MENU_FROM_NEW_LICENSE:
  case SECTION_MAIN_MENU_FROM_LICENSE:
  case SECTION_DEMO:
    return 0x54;
  case SECTION_MII_SELECT_1:
  case SECTION_MII_SELECT_2:
  case SECTION_LICENSE_SETTINGS_MENU:
    return 0x53;
  case SECTION_SINGLE_P_FROM_MENU:
  case SECTION_SINGLE_P_TT_CHANGE_CHARA:
  case SECTION_SINGLE_P_TT_CHANGE_COURSE:
  case SECTION_SINGLE_P_VS_NEXT_RACE:
  case SECTION_SINGLE_P_BT_NEXT_BATTLE:
  case SECTION_SINGLE_P_MR_CHOOSE_MISSION:
  case SECTION_SINGLE_P_CHAN_RACE_GHOST:
  case SECTION_SINGLE_P_LB_RACE_GHOST:
  case SECTION_SINGLE_P_LIST_RACE_GHOST:
  case SECTION_SEND_GHOST_TO_FRIEND:
  case SECTION_RACE_GHOST_FROM_CHAN_BOOT:
  case SECTION_WATCH_REPLAY_FROM_CHAN_BOOT:
  case SECTION_LOCAL_MULTIPLAYER:
    return 0x55;
  case SECTION_P1_WIFI:
  case SECTION_P1_WIFI_FROM_FROOM_RACE:
  case SECTION_P1_WIFI_FROM_FIND_FRIEND:
  case SECTION_P1_WIFI_VS_VOTING:
  case SECTION_P1_WIFI_BATTLE_VOTING:
  case SECTION_P2_WIFI_SELECT_MII:
  case SECTION_P2_WIFI:
  case SECTION_P2_WIFI_FROM_FROOM_RACE:
  case SECTION_P2_WIFI_FROM_FIND_FRIEND:
  case SECTION_P2_WIFI_VS_VOTING:
  case SECTION_P2_WIFI_BATTLE_VOTING:
  case SECTION_P1_WIFI_FROOM_VS_VOTING:
  case SECTION_P1_WIFI_FROOM_TEAMVS_VOTING:
  case SECTION_P1_WIFI_FROOM_BALLOON_VOTING:
  case SECTION_P1_WIFI_FROOM_COIN_VOTING:
  case SECTION_P2_WIFI_FROOM_VS_VOTING:
  case SECTION_P2_WIFI_FROOM_TEAMVS_VOTING:
  case SECTION_P2_WIFI_FROOM_BALLOON_VOTING:
  case SECTION_P2_WIFI_FROOM_COIN_VOTING:
    return 1;
  case SECTION_P1_WIFI_VS:
  case SECTION_P2_WIFI_VS:
    return 0x5b;
  case SECTION_P1_WIFI_VS_LIVEVIEW:
  case SECTION_P2_WIFI_VS_LIVEVIEW:
    return -1;
  case SECTION_P1_WIFI_BT:
  case SECTION_P2_WIFI_BT:
    return 0x5b;
  case SECTION_P1_WIFI_BT_LIVEVIEW:
  case SECTION_P2_WIFI_BT_LIVEVIEW:
    return -1;
  case SECTION_P1_WIFI_FRIEND_VS:
  case SECTION_P1_WIFI_FRIEND_TEAMVS:
  case SECTION_P1_WIFI_FRIEND_BALLOON:
  case SECTION_P1_WIFI_FRIEND_COIN:
  case SECTION_P2_WIFI_FRIEND_VS:
  case SECTION_P2_WIFI_FRIEND_TEAMVS:
  case SECTION_P2_WIFI_FRIEND_BALLOON:
  case SECTION_P2_WIFI_FRIEND_COIN:
    return 0x5b;
  case SECTION_WIFI_DISCONNECT_ERROR:
  case SECTION_WIFI_DISCONNECT_GENERAL:
    return -1;
  case SECTION_CHANNEL_FROM_MENU:
  case SECTION_CHANNEL_FROM_CHECK_RANKINGS:
  case SECTION_CHANNEL_FROM_DOWNLOADS:
    return 2;
  case SECTION_TIME_TRIAL_LEADERBOARDS:
  case SECTION_TOURNAMENT_LEADERBOARDS:
    return 3;
  case SECTION_GHOST_RACE_WITH_DATA:
  case SECTION_GHOST_RACE_WITHOUT_DATA:
  case SECTION_GHOST_RACE_NEXT_RACE:
  case SECTION_DOWNLOADED_GHOST_DATA:
  case SECTION_FRIENDS_LIST_1:
  case SECTION_FRIENDS_LIST_2:
  case SECTION_TOURNAMENT_2:
  case SECTION_TOURNAMENT_CHANGE_CHARA:
  case SECTION_TOURNAMENT_SUBMIT_RECORD:
  case SECTION_TOURNAMENT_WHEEL_ONLY:
  case SECTION_TOURNAMENT_WHEEL_ONLY_BOSSES:
  case SECTION_INVITE_FRIENDS_MSG_BOARD:
  case SECTION_DOWNLOAD_LATEST_DATA:
    return 1;
  case SECTION_OPTIONS:
  case SECTION_INSTALL_CHANNEL:
  case SECTION_CHOOSE_REGION:
  case SECTION_JOIN_MESSAGE_SERVICE:
    return 0x53;
  case SECTION_MSG_UNLOCK_ORANGE1:
  case SECTION_MSG_UNLOCK_ORANGE2:
  case SECTION_MSG_UNLOCK_BLUE:
  case SECTION_MSG_UNLOCK_YELLOW:
    return 0x73;
  case SECTION_BROKEN_MISSION_MODE:
    return -1;
  case 0x95:
  case 0x96:
  case 0x97:
  case 0x98:
  case 0x99:
    return -1;
  case 0x9a:
  case 0x9b:
  case 0x9c:
  case 0x9d:
  case 0x9e:
  case 0x9f:
  case 0xa0:
    return 2;
  case 0xa1:
  case 0xa2:
    return 3;
  case 0xa3:
  case 0xa4:
  case 0xa5:
  case 0xa6:
  case 0xa7:
  case 0xa8:
  case 0xa9:
    return 1;
  case 0xaa:
  case 0xab:
  case 0xac:
    return 4;
  case 0xad:
  case 0xae:
  case 0xaf:
  case 0xb0:
  case 0xb1:
  case 0xb2:
    return -1;
  default:
    return -1;
  }
}

u32 Section::getGroupId(SectionId sectionId) {
  switch (sectionId) {
  case SECTION_POWER_OFF_WII:
  case 0x1:
  case SECTION_ID_INSTALL_CHANNEL:
  case 0x3:
  case SECTION_RETURN_TO_WIIMENU_1:
  case SECTION_RETURN_TO_WIIMENU_2:
  case SECTION_TEST_6:
  case SECTION_TEST_7:
  case SECTION_TEST_8:
  case SECTION_TEST_9:
  case SECTION_TEST_A:
  case SECTION_TEST_B:
  case SECTION_TEST_C:
    return -1;
  case SECTION_TEST_D:
    return 8;
  case SECTION_TEST_E:
    return -1;
  case SECTION_TEST_F:
    return 9;
  case SECTION_CREATE_NEW_SAVE:
  case SECTION_CORRUPT_SAVE:
  case SECTION_COUNTRY_CHANGED:
  case SECTION_GAME_CANNOT_BE_SAVED:
  case SECTION_CANNOT_ACCESS_SYSTEM_MEMORY:
  case SECTION_CANNOT_ACCESS_MII_DATA:
  case SECTION_ESRB_NOTICE:
  case SECTION_RECOMMEND_60HZ_1:
  case SECTION_RECOMMEND_60HZ_2:
  case SECTION_GP_INTRO:
  case SECTION_VS_RACE_INTRO:
  case SECTION_BALLOON_BATTLE_INTRO:
  case SECTION_MISSION_BOSS_INTRO:
  case SECTION_COMPETITON_BOSS_INTRO:
  case SECTION_GP:
  case SECTION_TT:
  case SECTION_P1VS:
  case SECTION_P2VS:
  case SECTION_P3VS:
  case SECTION_P4VS:
  case SECTION_P1TEAM_VS:
  case SECTION_P2TEAM_VS:
  case SECTION_P3TEAM_VS:
  case SECTION_P4TEAM_VS:
  case SECTION_P1BATTLE:
  case SECTION_P2BATTLE:
  case SECTION_P3BATTLE:
  case SECTION_P4BATTLE:
  case SECTION_MISSION_MODE:
  case SECTION_TOURNAMENT:
  case SECTION_GP_REPLAY:
  case SECTION_TT_REPLAY:
  case SECTION_GHOST_RACE_1:
  case SECTION_GHOST_RACE_2:
  case SECTION_WATCH_GHOST_FROM_CHANNEL:
  case SECTION_WATCH_GHOST_FROM_DOWNLOADS:
  case SECTION_WATCH_GHOST_FROM_MENU:
    return -1;
  case SECTION_GP_AWARD:
  case SECTION_VS_RACE_AWARD:
  case SECTION_AWARD_37:
  case SECTION_AWARD_38:
    return 8;
  case SECTION_ENDING_NORMAL_A:
  case SECTION_ENDING_TRUE_A:
    return 9;
  case SECTION_ENDING_NORMAL_B:
  case SECTION_ENDING_TRUE_B:
    return 0xa;
  case SECTION_CONGRATULATIONS:
  case SECTION_CONGRATULATIONS_COMPLETE:
    return 0xb;
  case SECTION_MAIN_MENU_FROM_BOOT:
  case SECTION_MAIN_MENU_FROM_RESET:
  case SECTION_MAIN_MENU_FROM_MENU:
  case SECTION_MAIN_MENU_FROM_NEW_LICENSE:
  case SECTION_MAIN_MENU_FROM_LICENSE:
  case SECTION_DEMO:
    return 5;
  case SECTION_MII_SELECT_1:
  case SECTION_MII_SELECT_2:
  case SECTION_LICENSE_SETTINGS_MENU:
    return 6;
  case SECTION_SINGLE_P_FROM_MENU:
  case SECTION_SINGLE_P_TT_CHANGE_CHARA:
  case SECTION_SINGLE_P_TT_CHANGE_COURSE:
  case SECTION_SINGLE_P_VS_NEXT_RACE:
  case SECTION_SINGLE_P_BT_NEXT_BATTLE:
  case SECTION_SINGLE_P_MR_CHOOSE_MISSION:
  case SECTION_SINGLE_P_CHAN_RACE_GHOST:
  case SECTION_SINGLE_P_LB_RACE_GHOST:
  case SECTION_SINGLE_P_LIST_RACE_GHOST:
  case SECTION_SEND_GHOST_TO_FRIEND:
  case SECTION_RACE_GHOST_FROM_CHAN_BOOT:
  case SECTION_WATCH_REPLAY_FROM_CHAN_BOOT:
  case SECTION_LOCAL_MULTIPLAYER:
    return 7;
  case SECTION_P1_WIFI:
  case SECTION_P1_WIFI_FROM_FROOM_RACE:
  case SECTION_P1_WIFI_FROM_FIND_FRIEND:
  case SECTION_P1_WIFI_VS_VOTING:
  case SECTION_P1_WIFI_BATTLE_VOTING:
  case SECTION_P2_WIFI_SELECT_MII:
  case SECTION_P2_WIFI:
  case SECTION_P2_WIFI_FROM_FROOM_RACE:
  case SECTION_P2_WIFI_FROM_FIND_FRIEND:
  case SECTION_P2_WIFI_VS_VOTING:
  case SECTION_P2_WIFI_BATTLE_VOTING:
  case SECTION_P1_WIFI_FROOM_VS_VOTING:
  case SECTION_P1_WIFI_FROOM_TEAMVS_VOTING:
  case SECTION_P1_WIFI_FROOM_BALLOON_VOTING:
  case SECTION_P1_WIFI_FROOM_COIN_VOTING:
  case SECTION_P2_WIFI_FROOM_VS_VOTING:
  case SECTION_P2_WIFI_FROOM_TEAMVS_VOTING:
  case SECTION_P2_WIFI_FROOM_BALLOON_VOTING:
  case SECTION_P2_WIFI_FROOM_COIN_VOTING:
    return 3;
  case SECTION_P1_WIFI_VS:
  case SECTION_P2_WIFI_VS:
  case SECTION_P1_WIFI_VS_LIVEVIEW:
  case SECTION_P2_WIFI_VS_LIVEVIEW:
  case SECTION_P1_WIFI_BT:
  case SECTION_P2_WIFI_BT:
  case SECTION_P1_WIFI_BT_LIVEVIEW:
  case SECTION_P2_WIFI_BT_LIVEVIEW:
  case SECTION_P1_WIFI_FRIEND_VS:
  case SECTION_P1_WIFI_FRIEND_TEAMVS:
  case SECTION_P1_WIFI_FRIEND_BALLOON:
  case SECTION_P1_WIFI_FRIEND_COIN:
  case SECTION_P2_WIFI_FRIEND_VS:
  case SECTION_P2_WIFI_FRIEND_TEAMVS:
  case SECTION_P2_WIFI_FRIEND_BALLOON:
  case SECTION_P2_WIFI_FRIEND_COIN:
  case SECTION_WIFI_DISCONNECT_ERROR:
  case SECTION_WIFI_DISCONNECT_GENERAL:
    return -1;
  case SECTION_CHANNEL_FROM_MENU:
  case SECTION_CHANNEL_FROM_CHECK_RANKINGS:
  case SECTION_CHANNEL_FROM_DOWNLOADS:
    return 2;
  case SECTION_TIME_TRIAL_LEADERBOARDS:
  case SECTION_TOURNAMENT_LEADERBOARDS:
    return 4;
  case SECTION_GHOST_RACE_WITH_DATA:
  case SECTION_GHOST_RACE_WITHOUT_DATA:
  case SECTION_GHOST_RACE_NEXT_RACE:
  case SECTION_DOWNLOADED_GHOST_DATA:
  case SECTION_FRIENDS_LIST_1:
  case SECTION_FRIENDS_LIST_2:
  case SECTION_TOURNAMENT_2:
  case SECTION_TOURNAMENT_CHANGE_CHARA:
  case SECTION_TOURNAMENT_SUBMIT_RECORD:
  case SECTION_TOURNAMENT_WHEEL_ONLY:
  case SECTION_TOURNAMENT_WHEEL_ONLY_BOSSES:
  case SECTION_INVITE_FRIENDS_MSG_BOARD:
  case SECTION_DOWNLOAD_LATEST_DATA:
    return 3;
  case SECTION_OPTIONS:
  case SECTION_INSTALL_CHANNEL:
  case SECTION_CHOOSE_REGION:
  case SECTION_JOIN_MESSAGE_SERVICE:
    return 6;
  case SECTION_MSG_UNLOCK_ORANGE1:
  case SECTION_MSG_UNLOCK_ORANGE2:
  case SECTION_MSG_UNLOCK_BLUE:
  case SECTION_MSG_UNLOCK_YELLOW:
    return 0xc;
  case SECTION_BROKEN_MISSION_MODE:
    return -1;
  case 0x95:
  case 0x96:
  case 0x97:
  case 0x98:
  case 0x99:
  case 0x9a:
  case 0x9b:
  case 0x9c:
  case 0x9d:
  case 0x9e:
  case 0x9f:
  case 0xa0:
  case 0xa1:
  case 0xa2:
  case 0xa3:
  case 0xa4:
  case 0xa5:
  case 0xa6:
  case 0xa7:
  case 0xa8:
  case 0xa9:
  case 0xaa:
  case 0xab:
  case 0xac:
    return -1;
  case 0xad:
  case 0xae:
  case 0xaf:
  case 0xb0:
  case 0xb1:
  case 0xb2:
    return -1;
  default:
    return -1;
  }
}

u32 Section::func_80632080(SectionId sectionId) {
  switch (sectionId) {
  case SECTION_POWER_OFF_WII:
  case 0x1:
  case SECTION_ID_INSTALL_CHANNEL:
  case 0x3:
  case SECTION_RETURN_TO_WIIMENU_1:
  case SECTION_RETURN_TO_WIIMENU_2:
  case SECTION_TEST_6:
  case SECTION_TEST_7:
  case SECTION_TEST_8:
  case SECTION_TEST_9:
  case SECTION_TEST_A:
  case SECTION_TEST_B:
  case SECTION_TEST_C:
    return 0;
  case SECTION_TEST_D:
    return 1;
  case SECTION_TEST_E:
    return 0;
  case SECTION_TEST_F:
    return 1;
  case SECTION_CREATE_NEW_SAVE:
  case SECTION_CORRUPT_SAVE:
  case SECTION_COUNTRY_CHANGED:
  case SECTION_GAME_CANNOT_BE_SAVED:
  case SECTION_CANNOT_ACCESS_SYSTEM_MEMORY:
  case SECTION_CANNOT_ACCESS_MII_DATA:
  case SECTION_ESRB_NOTICE:
  case SECTION_RECOMMEND_60HZ_1:
  case SECTION_RECOMMEND_60HZ_2:
    return 0;
  case SECTION_GP_INTRO:
  case SECTION_VS_RACE_INTRO:
  case SECTION_BALLOON_BATTLE_INTRO:
  case SECTION_MISSION_BOSS_INTRO:
  case SECTION_COMPETITON_BOSS_INTRO:
    return 2;
  case SECTION_GP:
  case SECTION_TT:
  case SECTION_P1VS:
  case SECTION_P2VS:
  case SECTION_P3VS:
  case SECTION_P4VS:
  case SECTION_P1TEAM_VS:
  case SECTION_P2TEAM_VS:
  case SECTION_P3TEAM_VS:
  case SECTION_P4TEAM_VS:
  case SECTION_P1BATTLE:
  case SECTION_P2BATTLE:
  case SECTION_P3BATTLE:
  case SECTION_P4BATTLE:
  case SECTION_MISSION_MODE:
  case SECTION_TOURNAMENT:
  case SECTION_GP_REPLAY:
  case SECTION_TT_REPLAY:
  case SECTION_GHOST_RACE_1:
  case SECTION_GHOST_RACE_2:
    return 3;
  case SECTION_WATCH_GHOST_FROM_CHANNEL:
  case SECTION_WATCH_GHOST_FROM_DOWNLOADS:
  case SECTION_WATCH_GHOST_FROM_MENU:
  case SECTION_GP_AWARD:
  case SECTION_VS_RACE_AWARD:
  case SECTION_AWARD_37:
  case SECTION_AWARD_38:
  case SECTION_ENDING_NORMAL_A:
  case SECTION_ENDING_TRUE_A:
    return 1;
  case SECTION_ENDING_NORMAL_B:
  case SECTION_ENDING_TRUE_B:
  case SECTION_CONGRATULATIONS:
  case SECTION_CONGRATULATIONS_COMPLETE:
  case SECTION_MAIN_MENU_FROM_BOOT:
  case SECTION_MAIN_MENU_FROM_RESET:
  case SECTION_MAIN_MENU_FROM_MENU:
  case SECTION_MAIN_MENU_FROM_NEW_LICENSE:
  case SECTION_MAIN_MENU_FROM_LICENSE:
  case SECTION_DEMO:
  case SECTION_MII_SELECT_1:
  case SECTION_MII_SELECT_2:
  case SECTION_LICENSE_SETTINGS_MENU:
  case SECTION_SINGLE_P_FROM_MENU:
  case SECTION_SINGLE_P_TT_CHANGE_CHARA:
  case SECTION_SINGLE_P_TT_CHANGE_COURSE:
  case SECTION_SINGLE_P_VS_NEXT_RACE:
  case SECTION_SINGLE_P_BT_NEXT_BATTLE:
  case SECTION_SINGLE_P_MR_CHOOSE_MISSION:
  case SECTION_SINGLE_P_CHAN_RACE_GHOST:
  case SECTION_SINGLE_P_LB_RACE_GHOST:
  case SECTION_SINGLE_P_LIST_RACE_GHOST:
  case SECTION_SEND_GHOST_TO_FRIEND:
  case SECTION_RACE_GHOST_FROM_CHAN_BOOT:
  case SECTION_WATCH_REPLAY_FROM_CHAN_BOOT:
  case SECTION_LOCAL_MULTIPLAYER:
  case SECTION_P1_WIFI:
  case SECTION_P1_WIFI_FROM_FROOM_RACE:
  case SECTION_P1_WIFI_FROM_FIND_FRIEND:
  case SECTION_P1_WIFI_VS_VOTING:
  case SECTION_P1_WIFI_BATTLE_VOTING:
  case SECTION_P2_WIFI_SELECT_MII:
  case SECTION_P2_WIFI:
  case SECTION_P2_WIFI_FROM_FROOM_RACE:
  case SECTION_P2_WIFI_FROM_FIND_FRIEND:
  case SECTION_P2_WIFI_VS_VOTING:
  case SECTION_P2_WIFI_BATTLE_VOTING:
  case SECTION_P1_WIFI_FROOM_VS_VOTING:
  case SECTION_P1_WIFI_FROOM_TEAMVS_VOTING:
  case SECTION_P1_WIFI_FROOM_BALLOON_VOTING:
  case SECTION_P1_WIFI_FROOM_COIN_VOTING:
  case SECTION_P2_WIFI_FROOM_VS_VOTING:
  case SECTION_P2_WIFI_FROOM_TEAMVS_VOTING:
  case SECTION_P2_WIFI_FROOM_BALLOON_VOTING:
  case SECTION_P2_WIFI_FROOM_COIN_VOTING:
    return 0;
  case SECTION_P1_WIFI_VS:
  case SECTION_P2_WIFI_VS:
    return 3;
  case SECTION_P1_WIFI_VS_LIVEVIEW:
  case SECTION_P2_WIFI_VS_LIVEVIEW:
    return 1;
  case SECTION_P1_WIFI_BT:
  case SECTION_P2_WIFI_BT:
    return 3;
  case SECTION_P1_WIFI_BT_LIVEVIEW:
  case SECTION_P2_WIFI_BT_LIVEVIEW:
    return 1;
  case SECTION_P1_WIFI_FRIEND_VS:
  case SECTION_P1_WIFI_FRIEND_TEAMVS:
  case SECTION_P1_WIFI_FRIEND_BALLOON:
  case SECTION_P1_WIFI_FRIEND_COIN:
  case SECTION_P2_WIFI_FRIEND_VS:
  case SECTION_P2_WIFI_FRIEND_TEAMVS:
  case SECTION_P2_WIFI_FRIEND_BALLOON:
  case SECTION_P2_WIFI_FRIEND_COIN:
    return 3;
  case SECTION_WIFI_DISCONNECT_ERROR:
  case SECTION_WIFI_DISCONNECT_GENERAL:
  case SECTION_CHANNEL_FROM_MENU:
  case SECTION_CHANNEL_FROM_CHECK_RANKINGS:
  case SECTION_CHANNEL_FROM_DOWNLOADS:
  case SECTION_TIME_TRIAL_LEADERBOARDS:
  case SECTION_TOURNAMENT_LEADERBOARDS:
  case SECTION_GHOST_RACE_WITH_DATA:
  case SECTION_GHOST_RACE_WITHOUT_DATA:
  case SECTION_GHOST_RACE_NEXT_RACE:
  case SECTION_DOWNLOADED_GHOST_DATA:
  case SECTION_FRIENDS_LIST_1:
  case SECTION_FRIENDS_LIST_2:
  case SECTION_TOURNAMENT_2:
  case SECTION_TOURNAMENT_CHANGE_CHARA:
  case SECTION_TOURNAMENT_SUBMIT_RECORD:
  case SECTION_TOURNAMENT_WHEEL_ONLY:
  case SECTION_TOURNAMENT_WHEEL_ONLY_BOSSES:
  case SECTION_INVITE_FRIENDS_MSG_BOARD:
  case SECTION_DOWNLOAD_LATEST_DATA:
  case SECTION_OPTIONS:
  case SECTION_INSTALL_CHANNEL:
  case SECTION_CHOOSE_REGION:
  case SECTION_JOIN_MESSAGE_SERVICE:
  case SECTION_MSG_UNLOCK_ORANGE1:
  case SECTION_MSG_UNLOCK_ORANGE2:
  case SECTION_MSG_UNLOCK_BLUE:
  case SECTION_MSG_UNLOCK_YELLOW:
  case SECTION_BROKEN_MISSION_MODE:
    return 0;
  case 0x95:
  case 0x96:
  case 0x97:
  case 0x98:
  case 0x99:
  case 0x9a:
  case 0x9b:
  case 0x9c:
  case 0x9d:
  case 0x9e:
  case 0x9f:
  case 0xa0:
  case 0xa1:
  case 0xa2:
  case 0xa3:
  case 0xa4:
  case 0xa5:
  case 0xa6:
  case 0xa7:
  case 0xa8:
  case 0xa9:
  case 0xaa:
  case 0xab:
  case 0xac:
    return 0;
  case 0xad:
  case 0xae:
  case 0xaf:
  case 0xb0:
  case 0xb1:
  case 0xb2:
    return 0;
  default:
    return 0;
  }
}

u32 Section::getAudioStreamIdx(PageId pageId) {
  switch (pageId) {
  case PAGE_EMPTY:
    return 6;
  case PAGE_ESRB_NOTICE:
    return 6;
  case PAGE_HZ60_SUGGESTION:
  case PAGE_CORRUPT_SAVE_MGR:
  case PAGE_CANNOT_SAVE:
    return 6;
  case PAGE_SYSTEM_MEMORY_CORRUPT:
    return 6;
  case PAGE_MII_DATA_CORRUPT:
    return 6;
  case PAGE_GP_INTRO:
  case PAGE_VS_INTRO:
  case PAGE_BATTLE_INTRO:
  case PAGE_MISSION_INTRO:
  case PAGE_TOURNAMENTP_INTRO:
  case PAGE_GP_HUD:
  case PAGE_TT_HUD:
  case PAGE_P1VS_HUD:
  case PAGE_P2VS_HUD:
  case PAGE_P3VS_HUD:
  case PAGE_P4VS_HUD:
  case PAGE_P1BATTLE_HUD:
  case PAGE_P2BATTLE_HUD:
  case PAGE_P3BATTLE_HUD:
  case PAGE_P4BATTLE_HUD:
  case PAGE_MISSION_TOURNAMENT_HUD:
  case PAGE_GP_PAUSE_MENU:
  case PAGE_VS_RACE_PAUSE_MENU:
  case PAGE_TT_PAUSE_MENU:
  case PAGE_BATTLE_PAUSE_MENU:
  case PAGE_TOURNAMENT_PAUSE_MENU:
  case PAGE_GHOST_RACE_PAUSE_MENU:
  case PAGE_ABANDON_GHOST_RACE:
  case PAGE_QUIT_GHOST_RACE:
  case PAGE_GHOST_REPLAY_PAUSE_MENU:
  case PAGE_GP_ENDMENU:
  case PAGE_TT_ENDMENU:
  case PAGE_VS_RACEENDMENU:
  case PAGE_BATTLEENDMENU:
  case PAGE_BATTLE_FINALRACE_ENDMENU:
  case PAGE_MISSION_ENDMENU:
  case PAGE_TOURNAMENT_ENDMENU:
  case PAGE_GHOST_RACE_ENDMENU:
  case PAGE_GO_TO_FRIEND_ROSTER:
  case PAGE_TT_FRIENDGHOST_END:
  case PAGE_SEND_TOURNEY_RECORD:
  case PAGE_CHECK_RANKINGS:
  case PAGE_QUIT_CONFIRMATION:
  case PAGE_TT_SPLITS:
  case PAGE_TT_LEADERBOARDS:
  case PAGE_GPVS_LEADERBOARD_UPDATE:
  case PAGE_GPVS_TOTAL_LEADERBOARDS:
  case PAGE_WW_LEADERBOARDS_UPDATE:
  case PAGE_TEAMVS_TOTAL_LEADERBOARDS:
  case PAGE_BATTLE_LEADERBOARDS_UPDATE:
  case PAGE_BATTLE_TOTAL_LEADERBOARDS:
  case PAGE_COMPETITION_LEADERBOARD:
  case PAGE_GP_REPLAY_HUD:
  case PAGE_GHOST_RACE_HUD:
  case PAGE_GP_REPLAY_PAUSE:
  case PAGE_TT_REPLAY_PAUSE:
  case PAGE_WIPE:
  case PAGE_AWARD_FADE:
  case PAGE_AWARD_RESULTS:
  case PAGE_STAFF_ROLL:
  case PAGE_ENDING_MOVIE:
  case PAGE_CONGRATS_AFTER_CREDITS:
  case PAGE_WIFI_VS_HUD:
  case PAGE_P2WIFI_VS_HUD:
  case PAGE_WIFI_FRIENDVS_HUD:
  case PAGE_WIFI_FRIENDTEAMVS_HUD:
  case PAGE_WIFI_VS_RESULTS:
  case PAGE_WWRACEEND_COUNTDOWN:
  case PAGE_WWRACEEND_MENU:
  case PAGE_WWRACEEND_QUIT:
  case PAGE_WWRACEEND_WAIT:
  case PAGE_LIVEVS_VIEW_HUD:
  case PAGE_LIVEBATTLE_VIEW_HUD:
    return 6;
  case PAGE_START_RACE:
    return 6;
  case PAGE_AUTO_ENDING_TRANSPARENT:
    return 6;
  case PAGE_MESSAGE_BOX_TRANSPARENT:
    return 6;
  case PAGE_VOTERANDOM_MESSAGE_BOX:
  case PAGE_AUTO_ENDING:
  case PAGE_AUTO_ENDING2:
  case PAGE_MESSAGEBOX:
  case PAGE_APPROVE:
  case PAGE_YESNO_FULL:
  case PAGE_BEHIND_MAIN_MENU:
  case PAGE_BATTERY_MGR:
  case PAGE_LOW_BATTERY:
    return 6;
  case PAGE_TITLE:
    return 0;
  case PAGE_BLURRY_TITLE:
  case PAGE_TITLE_MOVIE:
    return 6;
  case PAGE_MAIN_MENU:
    return 5;
  case PAGE_MENU_BG:
    return 6;
  case PAGE_BACKMODEL:
    return 6;
  case PAGE_OPTIONS_BG:
    return 6;
  case PAGE_TOP_MENU_OVERLAY:
    return 6;
  case PAGE_BLINKING_PRESS_A:
    return 0;
  case PAGE_MII_SELECT:
  case PAGE_REGISTERED_PADS:
  case PAGE_REGISTER_PAD:
  case PAGE_PAIR_WII_REMOTES:
  case PAGE_CONFIRM_PAD:
    return 6;
  case PAGE_LICENSE_SELECT:
    return 5;
  case PAGE_LICENSE_CHANGE_MII:
  case PAGE_LICENSE_SETTINGS:
  case PAGE_ERASE_LICENSE:
    return 6;
  case PAGE_SINGLE_PLAYER_MENU:
  case PAGE_GP_CLASS_SELECT:
    return 0;
  case PAGE_CHARACTER_SELECT:
  case PAGE_KART_SELECT:
  case PAGE_DRIFT_SELECT:
    return 1;
  case PAGE_CUP_SELECT:
  case PAGE_COURSE_SELECT:
    return 2;
  case PAGE_GHOST_SELECT_SUPPORTING:
  case PAGE_GHOST_SELECT:
    return 2;
  case PAGE_VS_MODE_SELECT:
  case PAGE_VS_SETTINGS:
    return 0;
  case PAGE_VS_TEAMS_VIEW:
    return 1;
  case PAGE_BATTLE_MODE_SELECT:
    return 0;
  case PAGE_BATTLE_KART_SELECT:
    return 1;
  case PAGE_BATTLE_SETTINGS:
    return 0;
  case PAGE_BATTLE_CUP_SELECT:
  case PAGE_BATTLE_STAGE_SELECT:
    return 2;
  case PAGE_MISSION_LEVEL_SELECT_UNUSED:
  case PAGE_MISSION_SELECT_SUB:
  case PAGE_MISSION_INFORMATION_PROMPT:
  case PAGE_DRIFT_SELECT_WITH_ONE_OPTION:
  case PAGE_MISSION_TUTORIAL:
    return 2;
  case PAGE_MODEL_RENDERER:
    return 6;
  case PAGE_MULTIPLAYER_MENU:
    return 0;
  case PAGE_MULTIPLAYER_KART_SELECT:
  case PAGE_MULTIPLAYER_DRIFT_SELECT:
  case PAGE_MULTIPLAYER_TEAM_SELECT:
    return 1;
  case PAGE_WFC_CONNECT:
    return 0;
  case PAGE_WFC_DATA_STATEMENT:
  case PAGE_WFC_DATA_ALLOW:
  case PAGE_WFC_DISCONNECT:
  case PAGE_DISCONNECT_MGR:
  case PAGE_DISCONNECT_ERROR:
    return 6;
  case PAGE_APPROVE2P_WFC:
    return 6;
  case PAGE_WFC_MAIN:
    return 0;
  case PAGE_WFC_MODE_SELECT:
    return 1;
  case PAGE_WFC_FRIENDS_MENU:
    return 0;
  case PAGE_MKCHANNEL_FRIENDS_MENU:
    return 0;
  case PAGE_GLOBE_SEARCH:
    return 2;
  case PAGE_SELECT_STAGE_MGR:
  case PAGE_VR:
  case PAGE_VOTE:
    return 3;
  case PAGE_LIVE_VIEW_WAITING:
  case PAGE_DISABLEHOMEMENU:
    return 6;
  case PAGE_GLOBE:
    return 6;
  case PAGE_FRIEND_LIST:
  case PAGE_FRIEND_INFO:
    return 2;
  case PAGE_FRIEND_REMOVE:
  case PAGE_FRIEND_REMOVING:
    return 6;
  case PAGE_FRIEND_JOIN_MGR:
    return 6;
  case PAGE_FRIEND_ROOM_WAITING:
    return 2;
  case PAGE_FRIEND_ROOM_MANAGER:
    return 1;
  case PAGE_FRIEND_ROOM:
  case PAGE_FRIEND_ROOM_MESSAGES:
    return 6;
  case PAGE_GHOST_RACE_EXPLANATION:
    return 0;
  case PAGE_GHOST_RACE_MGR:
    return 6;
  case PAGE_GHOST_RACE_INFO:
    return 2;
  case PAGE_MKCHANNEL:
  case PAGE_CHANNEL_RANKING_CHOICE:
  case PAGE_CHANNEL_GHOST_CHOICE:
    return 6;
  case PAGE_REGISTERING_FRIEND:
  case PAGE_REGISTER_FRIEND:
  case PAGE_GHOST_MANAGER:
    return 6;
  case PAGE_COURSE_RANKING_GRAPH:
  case PAGE_COMPETITION_GHOST_SCATTER_PLOT:
  case PAGE_AA:
  case PAGE_MKCHANNEL_TOP_MENU:
  case PAGE_MKCHANNEL_BEHIND_0xAD:
  case PAGE_MKCHANNEL_GHOST_CHALLENGEWATCH:
  case PAGE_AE:
  case PAGE_AF:
  case PAGE_B0:
    return 6;
  case PAGE_B1:
  case PAGE_B2:
    return 6;
  case PAGE_RESIDES_BEHIND_0x4F_LOADS_0xB4:
    return 6;
  case PAGE_MKCHANNEL_DLD_GHOST_LIST:
    return 2;
  case PAGE_MKCHANNEL_ERASE_GHOST:
    return 6;
  case PAGE_B6:
  case PAGE_B7:
    return 6;
  case PAGE_B8:
    return 6;
  case PAGE_B9:
  case PAGE_COMPETITION_FOR_WHEEL_ONLY:
    return 6;
  case PAGE_BB:
  case PAGE_BC:
  case PAGE_BD:
  case PAGE_BE:
  case PAGE_MESSAGE_BOARD_INVITATION:
    return 6;
  case PAGE_OPTIONS:
  case PAGE_WIFI_OPTIONS:
  case PAGE_OPTION_EXPLANATION:
  case PAGE_OPTIONS_2CHOICES:
  case PAGE_OPTIONS_3CHOICES:
  case PAGE_REGION_OPTIONS:
  case PAGE_MASTER_OPTIONS:
  case PAGE_LARGE_INFO_BOX_WITH_SPINNER:
  case PAGE_OPTIONS_MESSAGEBOX:
  case PAGE_INFO_BOX_WITH_OK_PROMPT:
    return 6;
  case PAGE_MKCHANNEL_EXPLANATION:
  case PAGE_ADD_MKCHANNEL_PROMPT:
    return 6;
  case PAGE_DRAWS_BENEATH_SECTION_OPTIONS:
    return 6;
  case PAGE_UNLOCK:
  case PAGE_OVERALL_RECORDS:
  case PAGE_FAVOURITES:
  case PAGE_FRIEND_RECORDS:
  case PAGE_WFC_RECORDS:
  case PAGE_OTHER_RECORDS:
    return 6;
  default:
    return 6;
  }
}

} // namespace UI
