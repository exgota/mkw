#pragma once

#include <rk_types.h>

extern "C" void Panic(const char* file, int line, const char* format, ...);

namespace nw4r {
namespace ut {

//! Bidirectional list node
struct Node {
  void* pred;
  void* succ;
};

// Unlike modern "std::list"-like structures, list nodes are directly inherited
// by children, which saves a level of indirection.
struct List {
  void* head;
  void* tail;
  u16 count;
  u16 intrusion_offset;
};

void List_Init(List* pList, u16 intrusion_offset);
void List_Append(List* pList, void* pObj);
void List_Insert(List* pList, void* pTgt, void* pObj);
void List_Remove(List* pList, void* pObj);
// PAL: 0x800af180
void* List_GetNext(const List*, const void*);
// PAL: 0x800af1a0
void* List_GetPrev(const List*, const void*);
// PAL: 0x800af1c0
void* List_GetNth(const List* pList, unsigned short);
inline void* List_GetFirst(const List* pList) {
  return List_GetNext(pList, nullptr);
}
inline u16 List_GetSize(const List* list) {
  if (list == nullptr) {
    Panic("list.h", 0xcf, "NW4R:Pointer must not be NULL (list)");
  }
  return list->count;
}
// Seems to be not included as a symbol. Only inlined.
// void List_Prepend(List* pList, void* pObj);

} // namespace ut
} // namespace nw4r
