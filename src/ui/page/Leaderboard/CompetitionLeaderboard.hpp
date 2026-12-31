#pragma once

#include <ui/UITypes.hpp>
#include <ui/page/Leaderboard/GPVSLeaderboardUpdate.hpp>

namespace UI {

namespace Pages {

class CompetitionLeaderboard : public GPVSLeaderboardUpdate {
public:
    static const PageId id = PAGE_COMPETITION_LEADERBOARD;
    CompetitionLeaderboard() {} // 806255b8
    ~CompetitionLeaderboard() override; // 8085e3bc vtable 808daa48
    PageId getNextPage() const override; // 8085e3b4
    NW4R_UT_RTTI_DECL(CompetitionLeaderboard);
    void fillRows() override; // 8085de34
    int getRowCount() const override; // 8085e3ac
};
static_assert(sizeof(CompetitionLeaderboard) == 0x1a8);

} // namespace Pages

} // namespace UI
