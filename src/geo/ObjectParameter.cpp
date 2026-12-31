// ObjFlow.bin: the settings of every kind of course object, and a table that finds them by object id.

#include "geo/ObjectParameter.hpp"

#include "system/ResourceManager.hpp"

extern "C" int strcmp(const char* a, const char* b);

namespace Field {

ObjectParameter::ObjectParameter(const char* path) {
  const Header* header =
      static_cast<const Header*>(System::ResourceManager::getInstance()->getFile(0, path, nullptr));

  mNumEntries = header->nEntry;
  mpEntries = header->entries;
  mpRemapTable = reinterpret_cast<const s16*>(&mpEntries[mNumEntries]);
}

u16 ObjectParameter::getObjectIdByName(const char* key) const {
  s32 count = mNumEntries;
  for (s32 i = 0; i < count; i++) {
    if (strcmp(key, getEntry(i)->data.Name) == 0) {
      return getEntry(i)->ID;
    }
  }

  return 0;
}

} // namespace Field
