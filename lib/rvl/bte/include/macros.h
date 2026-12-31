#ifndef BTE_LOCAL_MACROS_H
#define BTE_LOCAL_MACROS_H
#ifndef ATTR_ALIGN
#define ATTR_ALIGN(x) __attribute__((aligned(x)))
#endif
#define ATTR_UNUSED __attribute__((unused))
#define ATTR_WEAK __attribute__((weak))
#define MIN(x, y) ((x) < (y) ? (x) : (y))
#define BOOLIFY_TERNARY(expr_) ((expr_) ? 1 : 0)
#define BOOLIFY_TERNARY_FALSE(expr_) ((expr_) ? 0 : 1)
#endif
