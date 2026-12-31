#include "nw4r/lyt/lyt_layout.h"
#include "nw4r/lyt/lyt_group.h"

namespace nw4r {

namespace lyt {

void Group::Init() {
    this->mbUserAllocated = false;
}

Group::Group() : mLink(), mPaneListLink() {
    Init();
    memset(this->mName, 0, sizeof(this->mName));
}

Group::Group(const res::Group *pResGroup, Pane *pRootPane) : mLink(), mPaneListLink() {
    Init();
    strncpy(this->mName, pResGroup->mName, NW4R_RES_NAME_SIZE);
    this->mName[NW4R_RES_NAME_SIZE] = '\0';
    const char *paneNameBase = detail::ConvertOffsToPtr<char>(pResGroup, sizeof(res::Group));

    for (int i = 0; i < pResGroup->paneNum; i++) {
        Pane *pFindPane = pRootPane->FindPaneByName(paneNameBase + i * NW4R_RES_NAME_SIZE, true);
        if (pFindPane) {
            AppendPane(pFindPane);
        }
    }
}

Group::~Group() {
    ut::LinkList<detail::PaneLink, 0>::Iterator it = this->mPaneListLink.GetBeginIter();
    while (it != this->mPaneListLink.GetEndIter()) {
        ut::LinkList<detail::PaneLink, 0>::Iterator currIt = it++;
        this->mPaneListLink.Erase(currIt);
        Layout::DeleteObj<detail::PaneLink>(&*currIt);
    }
}

void Group::AppendPane(Pane *pPane) {
    detail::PaneLink *pPaneLink = Layout::NewObj<detail::PaneLink>();
    if (pPaneLink) {
        pPaneLink->mTarget = pPane;
        this->mPaneListLink.PushBack(pPaneLink);
    }
}

GroupContainer::~GroupContainer() {
    ut::LinkList<Group, 4>::Iterator it = this->mGroupList.GetBeginIter();
    while (it != this->mGroupList.GetEndIter()) {
        ut::LinkList<Group, 4>::Iterator currIt = it++;
        this->mGroupList.Erase(currIt);
        if (!currIt->IsUserAllocated()) {
            Layout::DeleteObj<Group>(&*currIt);
        }
    }
}

void GroupContainer::AppendGroup(Group *pGroup) {
    this->mGroupList.PushBack(pGroup);
}

Group *GroupContainer::FindGroupByName(const char *findName) {
    for (ut::LinkList<Group, 4>::Iterator it = this->mGroupList.GetBeginIter(); it != this->mGroupList.GetEndIter();
         it++) {
        if (detail::EqualsResName(it->GetName(), findName)) {
            return &*it;
        }
    }
    return nullptr;
}

} // namespace lyt

} // namespace nw4r
