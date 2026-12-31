#ifndef VA_LIST_H
#define VA_LIST_H

#ifdef __cplusplus
extern "C" {
#endif

#ifndef __MWERKS__
typedef __builtin_va_list __va_list;
#else
typedef struct __va_list_struct {
    char gpr;
    char fpr;
    char reserved[2];
    char* input_arg_area;
    char* reg_save_area;
} __va_list[1];
#endif

typedef __va_list va_list;

#ifdef __cplusplus
}
#endif

#endif // VA_LIST_H