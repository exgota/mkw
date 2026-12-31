#include <ui/Page.hpp>
#include <ui/page/RaceMenu/BattleEnd.hpp>
#include <ui/page/RaceMenu/BattleFinalRaceEnd.hpp>
#include <ui/page/RaceMenu/BattlePause.hpp>
#include <ui/page/RaceMenu/CheckRankings.hpp>
#include <ui/page/RaceMenu/GPPause.hpp>
#include <ui/page/RaceMenu/GPRaceEnd.hpp>
#include <ui/page/RaceMenu/GPReplayPause.hpp>
#include <ui/page/RaceMenu/GhostRaceAbandon.hpp>
#include <ui/page/RaceMenu/GhostRaceEnd.hpp>
#include <ui/page/RaceMenu/GhostRacePause.hpp>
#include <ui/page/RaceMenu/GhostRaceQuit.hpp>
#include <ui/page/RaceMenu/GhostReplayPause.hpp>
#include <ui/page/RaceMenu/GoToFriendRoster.hpp>
#include <ui/page/RaceMenu/MissionEnd.hpp>
#include <ui/page/RaceMenu/QuitConfirmation.hpp>
#include <ui/page/RaceMenu/SendTournamentRecord.hpp>
#include <ui/page/RaceMenu/TTEnd.hpp>
#include <ui/page/RaceMenu/TTFriendGhostEnd.hpp>
#include <ui/page/RaceMenu/TTPause.hpp>
#include <ui/page/RaceMenu/TTReplayPause.hpp>
#include <ui/page/RaceMenu/TournamentEnd.hpp>
#include <ui/page/RaceMenu/TournamentPause.hpp>
#include <ui/page/RaceMenu/VSPause.hpp>
#include <ui/page/RaceMenu/VSRaceEnd.hpp>

using nw4r::ut::detail::RuntimeTypeInfo;

extern "C" {
RuntimeTypeInfo lbl_1_bss_6FA8(&UI::Page::typeInfo);
}

namespace UI {
namespace Pages {

RuntimeTypeInfo TTPause::typeInfo(&lbl_1_bss_6FA8);
RuntimeTypeInfo TTEnd::typeInfo(&lbl_1_bss_6FA8);
RuntimeTypeInfo TTReplayPause::typeInfo(&lbl_1_bss_6FA8);
RuntimeTypeInfo GPPause::typeInfo(&lbl_1_bss_6FA8);
RuntimeTypeInfo GPRaceEnd::typeInfo(&lbl_1_bss_6FA8);
RuntimeTypeInfo GPReplayPause::typeInfo(&lbl_1_bss_6FA8);
RuntimeTypeInfo VSPause::typeInfo(&lbl_1_bss_6FA8);
RuntimeTypeInfo VSRaceEnd::typeInfo(&lbl_1_bss_6FA8);
RuntimeTypeInfo BattlePause::typeInfo(&lbl_1_bss_6FA8);
RuntimeTypeInfo BattleEnd::typeInfo(&lbl_1_bss_6FA8);
RuntimeTypeInfo BattleFinalRaceEnd::typeInfo(&lbl_1_bss_6FA8);

} // namespace Pages
} // namespace UI

extern "C" {
RuntimeTypeInfo lbl_1_bss_6FD8(&lbl_1_bss_6FA8);
}

namespace UI {
namespace Pages {

RuntimeTypeInfo MissionEnd::typeInfo(&lbl_1_bss_6FA8);
RuntimeTypeInfo GhostRacePause::typeInfo(&lbl_1_bss_6FA8);
RuntimeTypeInfo GhostRaceAbandon::typeInfo(&lbl_1_bss_6FA8);
RuntimeTypeInfo GhostRaceQuit::typeInfo(&lbl_1_bss_6FA8);
RuntimeTypeInfo GhostRaceEnd::typeInfo(&lbl_1_bss_6FA8);
RuntimeTypeInfo GhostReplayPause::typeInfo(&lbl_1_bss_6FA8);
RuntimeTypeInfo TTFriendGhostEnd::typeInfo(&lbl_1_bss_6FA8);
RuntimeTypeInfo CheckRankings::typeInfo(&lbl_1_bss_6FA8);
RuntimeTypeInfo QuitConfirmation::typeInfo(&lbl_1_bss_6FA8);
RuntimeTypeInfo TournamentPause::typeInfo(&lbl_1_bss_6FA8);
RuntimeTypeInfo SendTournamentRecord::typeInfo(&lbl_1_bss_6FA8);
RuntimeTypeInfo TournamentEnd::typeInfo(&lbl_1_bss_6FA8);
RuntimeTypeInfo GoToFriendRoster::typeInfo(&lbl_1_bss_6FA8);

} // namespace Pages
} // namespace UI
