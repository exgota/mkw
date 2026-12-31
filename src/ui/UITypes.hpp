#pragma once

// Included by every UI header: basic types, handlers and forward declarations.

#include <rk_types.h>

#include <ui/ControlGroup.hpp>
#include <ui/External.hpp>
#include <ui/Handler.hpp>
#include <ui/Identifiers.hpp>
#include <ui/Lyt.hpp>
#include <ui/MessageGroup.hpp>

#include <egg/core/eggHeap.hpp>
#include <egg/math/eggVector.hpp>


namespace UI {

enum AspectRatio {
  ASPECT_RATIO_4_3 = 0,
  ASPECT_RATIO_16_9 = 1,
};

class ControlManipulator;
class LayoutUIControl;
class MainLayout;
class ManipulatorManager;
class MiiGroup;
class Page;
class PushButton;
class Section;
class UIControl;

namespace Text {
class Info;
}

namespace Pages {
class Click;
class Menu;
} // namespace Pages

// Returns the object as T if its runtime type is T or derives from it.
template <typename T, typename Base> inline T* derivedCast(Base* object) {
  const nw4r::ut::detail::RuntimeTypeInfo* type =
      nw4r::ut::detail::GetTypeInfoFromPtr_(static_cast<T*>(nullptr));
  if (object && object->GetRuntimeTypeInfo()->IsDerivedFrom(type)) {
    return (T*)object;
  }
  return nullptr;
}

template <typename T, typename Base> inline T* dynamicCast(Base* object) {
  if (object == nullptr) {
    return nullptr;
  }
  return derivedCast<T>(object);
}

} // namespace UI
