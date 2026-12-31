#ifndef VF_LOCAL_MACROS_H
#define VF_LOCAL_MACROS_H
#ifndef ATTR_ALIGN
#define ATTR_ALIGN(x) __attribute__((aligned(x)))
#endif
#ifndef ATTRIBUTE_ALIGN
#define ATTRIBUTE_ALIGN(x) __attribute__((aligned(x)))
#endif
#define ATTR_UNUSED __attribute__((unused))
#define ATTR_WEAK __attribute__((weak))
#define MIN(x, y) ((x) < (y) ? (x) : (y))
#define ROUND_DOWN_PTR(x, align) ((void*)((unsigned long)(x) & -(align)))
#endif
