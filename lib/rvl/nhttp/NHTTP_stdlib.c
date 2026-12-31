#include <rk_types.h>
#include <string.h>

void* NHTTPi_memcpy(void* dst, const void* src, u32 len) {
    return memcpy(dst, src, len);
}

u32 NHTTPi_strlen(const char* str) {
    return strlen(str);
}

int NHTTPi_strcmp(const char* s1, const char* s2) {
    return strcmp(s1, s2);
}

void* NHTTPi_memclr(void* ptr, u32 len) {
    return memset(ptr, 0, len);
}

static inline int to_lower_ch(char c) {
    return ((c >= 'A') & (c <= 'Z')) ? (c + 0x20) : c;
}

int NHTTPi_strnicmp(const char* s1, const char* s2, int len) {
    for (; len > 0; len--) {
        char c1 = *s1++;
        char c2 = *s2++;
        if (c1 == '\0' || c2 == '\0') {
            if (c1 == '\0' && c2 == '\0') {
                len = 0;
                break;
            }
        }
        if (to_lower_ch(c1) != to_lower_ch(c2)) {
            break;
        }
    }
    return len;
}

int NHTTPi_getUrlEncodedSize(const char* str) {
    int size = 0;
    char c = *str++;

    while (c != '\0') {
        if ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') ||
            (c >= 'a' && c <= 'z') || c == ' ') {
            size += 1;
        } else {
            size += 3;
        }
        c = *str++;
    }
    return size;
}

int NHTTPi_getUrlEncodedSize2(const char* str, int len) {
    int size = 0;
    char c = *str++;
    int i;

    for (i = 0; i < len; i++) {
        if ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') ||
            (c >= 'a' && c <= 'z') || c == ' ') {
            size += 1;
        } else {
            size += 3;
        }
        c = *str++;
    }
    return size;
}

int NHTTPi_encodeUrlChar(char* dst, char c) {
    if (c == ' ') {
        *dst = '+';
        return 1;
    }
    if ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) {
        *dst = c;
        return 1;
    }
    {
        int hi = ((u8)c >> 4) & 0xF;
        int lo = (u8)c & 0xF;
        dst[0] = '%';
        dst[1] = (char)(hi < 10 ? hi + '0' : hi + 'A' - 10);
        dst[2] = (char)(lo < 10 ? lo + '0' : lo + 'A' - 10);
    }
    return 3;
}

int NHTTPi_strToHex(const char* str, int len) {
    int i;
    int val;
    int started;

    if (len > 8) {
        return -1;
    }
    if ((len == 8) & (str[0] > '7')) {
        return -1;
    }

    val = 0;
    started = 0;
    for (i = 0; i < len; i++, str++) {
        char c = (char)to_lower_ch(*str);
        if (c >= '0' && c <= '9') {
            val = (val << 4) + (c - '0');
            started = 1;
        } else if (c >= 'a' && c <= 'f') {
            val = (val << 4) + (c - 'a' + 10);
            started = 1;
        } else {
            if (started && (c == ' ' || c == '\0')) {
                break;
            }
            if (!started && c == ' ') {
                continue;
            }
            return -1;
        }
    }
    return val;
}

int NHTTPi_strToInt(const char* str, int len) {
    int val;
    int started;
    int i;

    if (len > 10) {
        return -1;
    }

    val = 0;
    started = 0;
    for (i = 0; i < len; i++, str++) {
        char c = *str;
        if (started && (c == ' ' || c == '\0')) {
            break;
        }
        if (!started && c == ' ') {
            continue;
        }
        if (c < '0' || c > '9') {
            return -1;
        }
        {
            int prev = val;
            val = val * 10 + (c - '0');
            started = 1;
            if (prev > val) {
                return -1;
            }
        }
    }
    return val;
}

int NHTTPi_intToStr(char* dst, u32 val) {
    u32 pow10[9] = {
        1000000000, 100000000, 10000000, 1000000, 100000,
        10000, 1000, 100, 10,
    };
    int i;
    int started;
    int len;
    len = 0;
    started = 0;

    for (i = 0; i < 9; i++) {
        if (val >= pow10[i]) {
            u32 digit = val / pow10[i];
            started = 1;
            val -= digit * pow10[i];
            dst[len++] = (char)(digit + '0');
        } else if (started) {
            dst[len++] = '0';
        }
    }
    dst[len++] = (char)(val + '0');
    return len;
}

int NHTTPi_compareToken(const char* s1, const char* s2) {
    while ((((*s1 >= 'A') & (*s1 <= 'Z')) ? (*s1 + 0x20) : *s1) ==
           (((*s2 >= 'A') & (*s2 <= 'Z')) ? (*s2 + 0x20) : *s2)) {
        if (*s1 == '\0' || *s1 == ' ') {
            return 0;
        }
        s1++;
        s2++;
    }
    return -1;
}

int NHTTPi_strtonum(const char* str, int len) {
    int val;
    int digits;
    digits = 0;
    val = 0;

    while (len != 0) {
        if (*str != ' ') {
            if ((*str >= '0') & (*str <= '9')) {
                val = val * 10 + (*str - '0');
                digits++;
                if (digits > 9) {
                    return -1;
                }
            }
        }
        len--;
        str++;
    }
    if (digits == 0) {
        return -1;
    }
    return val;
}

int NHTTPi_memfind(const char* buf, int bufLen, const char* pat, int patLen) {
    int i;

    if (bufLen < patLen) {
        return -1;
    }
    for (i = 0; i < bufLen - patLen + 1; i++) {
        if (pat[0] == buf[i]) {
            int j;
            const char* p1 = buf + i;
            for (j = 1; j < patLen; j++) {
                if (p1[j] != pat[j]) {
                    break;
                }
            }
            if (j == patLen) {
                return 0;
            }
        }
    }
    return -1;
}

int NHTTPi_Base64Encode(char* dst, const char* src) {
    const char* table = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    char* p = dst;
    int len = (int)strlen(src);
    int i;

    for (i = 0; i < len; i += 3) {
        *p++ = table[src[0] >> 2];
        *p++ = table[((src[0] & 3) << 4) + (src[1] >> 4)];
        *p++ = table[((src[1] & 0xF) << 2) + (src[2] >> 6)];
        *p++ = table[src[2] & 0x3F];
        src += 3;
    }

    if (i == len + 1) {
        p[-1] = '=';
    } else if (i == len + 2) {
        p[-2] = '=';
        p[-1] = '=';
    }
    *p = '\0';
    return (int)strlen(dst);
}
