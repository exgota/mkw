#ifndef __STDC_STDDEF_H__
#define __STDC_STDDEF_H__

// IWYU pragma: begin_exports

#include "__internal/__NULL.h"
#include "__internal/__size_t.h"

#ifdef __MWERKS__
#define offsetof(type, member_designator) ((size_t) & (((type*)0)->member_designator))
#else
#define offsetof(type, member_designator) __builtin_offsetof(type, member_designator)
#endif

// IWYU pragma: end_exports

#endif  // __STDC_STDDEF_H__
