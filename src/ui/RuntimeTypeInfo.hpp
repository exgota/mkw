#pragma once

// Type information of the page classes: a chain from a class to its base classes, compared by address.
struct RuntimeTypeInfo {
  const RuntimeTypeInfo* parent;

  RuntimeTypeInfo(const RuntimeTypeInfo* parent) : parent(parent) {}

  bool IsDerivedFrom(const RuntimeTypeInfo* info) const {
    for (const RuntimeTypeInfo* it = this; it != 0; it = it->parent) {
      if (it == info) {
        return true;
      }
    }
    return false;
  }
};
