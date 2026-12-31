#include <rk_types.h>
#include <stdio.h>

extern int printf(const char* fmt, ...);
extern void* NHTTPi_alloc(u32 size, int align);
extern void NHTTPi_SetError(void* bgnEnd, int err);
extern int NHTTPi_compareToken(const char* s1, const char* s2);
extern u32 NHTTPi_strlen(const char* str);
extern int NHTTPi_memfind(const char* buf, int bufLen, const char* pat, int patLen);

typedef struct NHTTPHdrNode {
    struct NHTTPHdrNode* prev;
    struct NHTTPHdrNode* next;
    const char* label;
    const char* value;
    int valueLen;
    int unk14;
} NHTTPHdrNode;

typedef struct NHTTPReqPartial {
    u32 unk00;
    int isSent;
    u32 unk08;
    u32 unk0C;
    int isRawPost;
    u8 pad14[0x1C];
    NHTTPHdrNode* hdrList;
    NHTTPHdrNode* postList;
    char boundary[20];
} NHTTPReqPartial;

const char NHTTPi_defaultBoundary[] = "--t9Sf4yfjf1RtvDu3AA";

int addHdrList(NHTTPHdrNode** headPtr, void* bgnEnd, const char* label, const char* value) {
    int found = 0;
    NHTTPHdrNode* node = *headPtr;

    if (node != NULL) {
        if (NHTTPi_compareToken(label, node->label) != 0) {
            node = node->next;
            while (node != *headPtr) {
                if (NHTTPi_compareToken(label, node->label) == 0) {
                    found = 1;
                    break;
                }
                node = node->next;
            }
        } else {
            found = 1;
        }
    }

    if (found) {
        node->value = value;
    } else {
        node = (NHTTPHdrNode*)NHTTPi_alloc(sizeof(NHTTPHdrNode), 4);
        if (node == NULL) {
            printf("failed to allocate memory\n");
            NHTTPi_SetError(bgnEnd, 1);
            return 0;
        }
        node->label = label;
        node->value = value;
        node->valueLen = 0;
        node->unk14 = 0;

        if (*headPtr != NULL) {
            node->prev = (*headPtr)->prev;
            node->next = *headPtr;
            (*headPtr)->prev->next = node;
            (*headPtr)->prev = node;
        } else {
            node->next = node;
            node->prev = node;
            *headPtr = node;
        }
    }

    return 1;
}

NHTTPHdrNode* NHTTPi_getHdrFromList(NHTTPHdrNode** headPtr) {
    NHTTPHdrNode* node = *headPtr;
    if (node != NULL) {
        if (node != node->prev) {
            node->prev->next = node->next;
            node->next->prev = node->prev;
            *headPtr = node->next;
        } else {
            *headPtr = NULL;
        }
    }
    return node;
}

int NHTTP_AddHeaderField(NHTTPReqPartial* req, void* bgnEnd, const char* label, const char* value) {
    if (req->isSent != 0) {
        return 0;
    }
    return addHdrList(&req->hdrList, bgnEnd, label, value);
}

static inline int checkBoundary(NHTTPReqPartial* req, const char* value, int len) {
    if (NHTTPi_memfind(value, len, req->boundary + 2, 18) < 0) {
        return 1;
    }
    {
        int pos;
        for (pos = 19; pos >= 2; pos--) {
            char c = req->boundary[pos];
            char orig = NHTTPi_defaultBoundary[pos];
            for (;;) {
                u8 next = c;
                next++;
                if (next == '{') {
                    next = '0';
                } else if (next == '[') {
                    next = 'a';
                } else if (next == ':') {
                    next = 'A';
                }
                c = next;
                req->boundary[pos] = c;
                if (c == orig) {
                    break;
                }
                if (NHTTPi_memfind(value, len, req->boundary + 2, 18) < 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

int NHTTP_AddPostDataAscii(NHTTPReqPartial* req, void* bgnEnd, const char* label, const char* value) {
    int ret = 0;
    int len = 0;
    int ok;

    if (req->isSent != 0) {
        return 0;
    }
    if (req->isRawPost != 0) {
        printf("already called NHTTPAddPostDataRaw (exclusive fucntion)\n");
        return 0;
    }
    if (value != NULL) {
        len = (int)NHTTPi_strlen(value);
    }

    ok = checkBoundary(req, value, len);
    if (ok != 0) {
        ret = addHdrList(&req->postList, bgnEnd, label, value);
        if (ret != 0) {
            req->postList->prev->valueLen = len;
        }
    }
    return ret;
}
