#pragma once

// Include this in the files that call PageManipulatorManager::setGlobalHandler or
// ControlManipulator::setAction. It is not part of Manipulator.hpp because the inline bodies
// instantiate the holders, and that decides where the vtables of the holders are placed.

#include <ui/ctrl/Manipulator.hpp>

// The pages that are not converted yet call these functions by their plain names.
extern "C" void PageInputManager_setHandler(UI::PageManipulatorManager* manager, s32 action,
    const UI::PtmfHolderBase_1A<void, u32>& handler, bool isTriggered);
extern "C" void ControlInputManager_setHandler(UI::ControlManipulator* manipulator, s32 action,
    const UI::PtmfHolderBase_2A<void, u32, u32>& handler, bool repeatable);

namespace UI {

inline void PageManipulatorManager::setGlobalHandler(
    Action input, const PtmfHolderBase_1A<void, u32>& handler, bool isTriggered) {
    PageInputManager_setHandler(this, input, handler, isTriggered);
}

inline void ControlManipulator::setAction(
    Action id, const PtmfHolderBase_2A<void, u32, u32>& handler, bool repeatable) {
    ControlInputManager_setHandler(this, id, handler, repeatable);
}

} // namespace UI
