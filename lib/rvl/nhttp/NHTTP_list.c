#include <rk_types.h>

extern void* NHTTPi_alloc(u32 size, int align);
extern void NHTTPi_free(void* ptr);
extern void* NHTTPi_getHdrFromList(void** headPtr);
extern void* NHTTPi_Request2Connection(void* sysInfo, void* req);
extern void NHTTPi_destroyRequestObject(void* sysInfo, void* req);
extern void NHTTPi_CompleteCallback(void* sysInfo, void* conn);

typedef struct NHTTPReqQueueNode {
    struct NHTTPReqQueueNode* prev;
    struct NHTTPReqQueueNode* next;
    int id;
    void* req;
    int socketFd;
} NHTTPReqQueueNode;

typedef struct NHTTPListInfo {
    NHTTPReqQueueNode* head;
    int nextId;
} NHTTPListInfo;

typedef struct NHTTPConnPartial {
    u32 unk00;
    int error;
} NHTTPConnPartial;

void NHTTPi_InitListInfo(NHTTPListInfo* info) {
    info->head = NULL;
    info->nextId = 0;
}

int NHTTPi_setReqQueue(NHTTPListInfo* info, void* req) {
    int id = -1;
    NHTTPReqQueueNode* node = (NHTTPReqQueueNode*)NHTTPi_alloc(sizeof(NHTTPReqQueueNode), 4);
    if (node != NULL) {
        if (info->head != NULL) {
            node->prev = info->head->prev;
            node->next = info->head;
            info->head->prev->next = node;
            info->head->prev = node;
        } else {
            node->prev = node;
            node->next = node;
            info->head = node;
        }
        node->id = info->nextId++;
        node->req = req;
        node->socketFd = -1;
        id = node->id;
        if (info->nextId < 0) {
            info->nextId = 0;
        }
    }
    return id;
}

int NHTTPi_freeReqQueue(NHTTPListInfo* info, void* sysInfo, int id) {
    NHTTPReqQueueNode* found = NULL;
    NHTTPReqQueueNode* head;
    NHTTPReqQueueNode* p;
    int ret = 0;

    head = info->head;
    if (head != NULL) {
        if (head->id == id) {
            found = head;
        } else {
            p = head->next;
            while (p != head) {
                if (p->id == id) {
                    found = p;
                    break;
                }
                p = p->next;
            }
        }
    }

    if (found != NULL) {
        NHTTPConnPartial* conn;
        if (head != head->prev) {
            found->prev->next = found->next;
            found->next->prev = found->prev;
            if (info->head == found) {
                info->head = found->next;
            }
        } else {
            info->head = NULL;
        }

        conn = (NHTTPConnPartial*)NHTTPi_Request2Connection(sysInfo, found->req);
        NHTTPi_destroyRequestObject(sysInfo, found->req);
        NHTTPi_free(found);
        if (conn != NULL) {
            conn->error = 8;
            NHTTPi_CompleteCallback(sysInfo, conn);
        }
        ret = 1;
    }

    return ret;
}

void NHTTPi_allFreeReqQueue(NHTTPListInfo* info, void* sysInfo) {
    while (info->head != NULL) {
        NHTTPi_freeReqQueue(info, sysInfo, info->head->id);
    }
}

void* NHTTPi_getReqFromReqQueue(void** headPtr) {
    return NHTTPi_getHdrFromList(headPtr);
}
