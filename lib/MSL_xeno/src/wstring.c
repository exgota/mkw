#include "PowerPC_EABI_Support/MSL_C/MSL_Common/wstring.h"

// wcslen, wcscpy, wcsncpy, wcscmp are in MSL/src/wchar.c

wchar_t* wcschr(const wchar_t *str, const wchar_t chr) {
    const wchar_t* p = (wchar_t*)str - 1;
    wchar_t c = (chr & 0xFFFF);
    wchar_t ch;

    while (ch = (*++p& 0xFFFF)) {
        if (ch == c) {
            return ((wchar_t*)p);
        }
    }
    
    return (c ? 0 : (wchar_t*)p);
}

//unused
void wcscoll(){
}

//unused
void wcsxfrm(){
}

//unused
void wcsrchr(){
}

//unused
void wcspbrk(){
}

//unused
void wcsspn(){
}

//unused
void wcscspn(){
}

//unused
void wcstok(){
}

//unused
void wcsstr(){
}
