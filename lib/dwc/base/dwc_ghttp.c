#include <dwc/common/dwc_error.h>
#include <dwc/common/dwc_memfunc.h>
#include <dwc/common/dwc_report.h>
#include <dwc/common/dwci_error.h>
#include <gamespy/ghttp/ghttp.h>
#include <string.h>

typedef enum {
  DWC_GHTTP_SUCCESS = 0,
  DWC_GHTTP_OUT_OF_MEMORY,
  DWC_GHTTP_BUFFER_OVERFLOW,
  DWC_GHTTP_PARSE_URL_FAILED,
  DWC_GHTTP_HOST_LOOKUP_FAILED,
  DWC_GHTTP_SOCKET_FAILED,
  DWC_GHTTP_CONNECT_FAILED,
  DWC_GHTTP_BAD_RESPONSE,
  DWC_GHTTP_REQUEST_REJECTED,
  DWC_GHTTP_UNAUTHORIZED,
  DWC_GHTTP_FORBIDDEN,
  DWC_GHTTP_FILE_NOT_FOUND,
  DWC_GHTTP_SERVER_ERROR,
  DWC_GHTTP_FILE_WRITE_FAILED,
  DWC_GHTTP_FILE_READ_FAILED,
  DWC_GHTTP_FILE_INCOMPLETE,
  DWC_GHTTP_FILE_TOO_BIG,
  DWC_GHTTP_ENCRYPTION_ERROR,
  DWC_GHTTP_MEMORY_ERROR = 20,
  DWC_GHTTP_FAILED_TO_OPEN_FILE = -8,
  DWC_GHTTP_INVALID_POST = -7,
  DWC_GHTTP_INSUFFICIENT_MEMORY = -6,
  DWC_GHTTP_INVALID_FILE_NAME = -5,
  DWC_GHTTP_INVALID_BUFFER_SIZE = -4,
  DWC_GHTTP_INVALID_URL = -3,
  DWC_GHTTP_UNSPECIFIED_ERROR = -2,
  DWC_GHTTP_IN_ERROR = -1
} DWCGHTTPResult;

typedef void (*DWCGHTTPCompletedCallback)(const char* buf, int len,
                                          DWCGHTTPResult result, void* param);
typedef void (*DWCGHTTPProgressCallback)(GHTTPState state, const char* buf,
                                         int len, int bytesReceived,
                                         int totalSize, void* param);

typedef struct DWCGHTTPParamInit {
  void* param;
  DWCGHTTPCompletedCallback completedCallback;
  DWCGHTTPProgressCallback progressCallback;
  BOOL buffer_clear;
} DWCGHTTPParamInit;

typedef struct DWCGHTTPParam {
  DWCGHTTPParamInit init;
  char* buffer;
  GHTTPRequest req;
  struct DWCGHTTPParam* next;
} DWCGHTTPParam;

static s32 s_ghttpInitCount;
static DWCGHTTPParam* s_paramList;

DWCGHTTPResult DWCi_HandleGHTTPError(DWCGHTTPResult result);
void DWCi_RemoveDWCGHTTPParamEntry(DWCGHTTPParam* entry);

static DWCGHTTPParam* DWCi_AddDWCGHTTPParamEntry(DWCGHTTPParamInit* init) {
  DWCGHTTPParam* entry =
      (DWCGHTTPParam*)DWC_Alloc(DWC_ALLOCTYPE_GHTTP, sizeof(DWCGHTTPParam));
  if (entry == NULL) {
    return NULL;
  }

  entry->init = *init;
  entry->next = NULL;
  entry->buffer = NULL;

  if (s_paramList == NULL) {
    s_paramList = entry;
    return entry;
  } else {
    entry->next = s_paramList;
    s_paramList = entry;
    return entry;
  }
}

BOOL DWC_InitGHTTP(const char* gamename) {
  (void)gamename;
  DWC_Printf(DWC_REPORTFLAG_DEBUG, "DWC_InitGHTTP\n");
  ghttpStartup();
  s_ghttpInitCount++;
  return TRUE;
}

BOOL DWC_ShutdownGHTTP(void) {
  DWCGHTTPParam* cur;
  DWCGHTTPParam* next;

  DWC_Printf(DWC_REPORTFLAG_DEBUG, "DWC_ShutdownGHTTP\n");
  if (s_ghttpInitCount <= 0) {
    return TRUE;
  }

  ghttpCleanup();
  s_ghttpInitCount--;
  if (s_ghttpInitCount == 0) {
    next = s_paramList;
    while (next != NULL) {
      cur = next;
      next = next->next;
      if (cur->buffer != NULL) {
        DWC_Free(DWC_ALLOCTYPE_GHTTP, cur->buffer, 0);
      }
      DWC_Free(DWC_ALLOCTYPE_GHTTP, cur, 0);
    }
    s_paramList = NULL;
  }

  return TRUE;
}

BOOL DWC_ProcessGHTTP(void) {
  if (DWCi_IsError()) {
    return FALSE;
  }
  ghttpThink();
  return TRUE;
}

GHTTPBool GHTTPCompletedCallback(GHTTPRequest request, GHTTPResult result,
                                 char* buffer, GHTTPByteCount bufferLen,
                                 void* param) {
  DWCGHTTPParam* dwcParam = (DWCGHTTPParam*)param;
  DWCGHTTPCompletedCallback callback = dwcParam->init.completedCallback;
  BOOL bufferClear = dwcParam->init.buffer_clear;

  (void)request;
  DWC_Printf(DWC_REPORTFLAG_DEBUG, "GHTTPCompleteCallback result : %d\n",
             result);

  if (callback != NULL) {
    if (result == GHTTPSuccess) {
      callback(buffer, bufferLen, (DWCGHTTPResult)result, dwcParam->init.param);
    } else {
      if (bufferLen > 0) {
        char* tmp = (char*)DWC_Alloc(DWC_ALLOCTYPE_GHTTP, bufferLen + 1);
        memcpy(tmp, buffer, bufferLen);
        tmp[bufferLen] = '\0';
        DWC_Printf(DWC_REPORTFLAG_DEBUG, "%s\n", buffer);
        DWC_Free(DWC_ALLOCTYPE_GHTTP, tmp, 0);
      }
      DWCi_HandleGHTTPError((DWCGHTTPResult)result);
      callback(NULL, 0, (DWCGHTTPResult)result, dwcParam->init.param);
    }
  } else {
    DWC_Printf(DWC_REPORTFLAG_DEBUG, "Callback is NULL\n");
  }

  if (result != GHTTPSuccess || bufferClear == TRUE) {
    if (dwcParam->buffer != NULL) {
      DWC_Free(DWC_ALLOCTYPE_GHTTP, dwcParam->buffer, 0);
    } else {
      bufferClear = TRUE;
    }
  }

  DWCi_RemoveDWCGHTTPParamEntry(dwcParam);
  return bufferClear ? GHTTPTrue : GHTTPFalse;
}

void GHTTPProgressCallback(GHTTPRequest request, GHTTPState state,
                           const char* buffer, GHTTPByteCount bufferLen,
                           GHTTPByteCount bytesReceived,
                           GHTTPByteCount totalSize, void* param) {
  DWCGHTTPParam* dwcParam = (DWCGHTTPParam*)param;
  (void)request;
  if (dwcParam->init.progressCallback != NULL) {
    dwcParam->init.progressCallback(state, buffer, bufferLen, bytesReceived,
                                    totalSize, dwcParam->init.param);
  }
}

void DWC_GHTTPNewPost(GHTTPPost* post) {
  DWC_Printf(DWC_REPORTFLAG_DEBUG, "DWC_GHTTPNewPost\n");
  *post = ghttpNewPost();
  if (post == NULL) {
    DWCi_HandleGHTTPError(DWC_GHTTP_INSUFFICIENT_MEMORY);
    DWC_Printf(DWC_REPORTFLAG_DEBUG, "DWC_Alloc Error\n");
  }
}

int DWC_PostGHTTPData(const char* url, GHTTPPost* post,
                      DWCGHTTPCompletedCallback completedCallback,
                      void* param) {
  DWCGHTTPParamInit init;
  DWCGHTTPParam* dwcParam;
  GHTTPRequest req;

  DWC_Printf(DWC_REPORTFLAG_DEBUG, "DWC_PostGHTTPData\n");
  if (DWCi_IsError()) {
    return DWC_GHTTP_IN_ERROR;
  }

  init.param = param;
  init.completedCallback = completedCallback;
  init.progressCallback = NULL;
  init.buffer_clear = TRUE;
  dwcParam = DWCi_AddDWCGHTTPParamEntry(&init);
  if (dwcParam == NULL) {
    DWCi_HandleGHTTPError(DWC_GHTTP_INSUFFICIENT_MEMORY);
    DWC_Printf(DWC_REPORTFLAG_DEBUG, "DWC_Alloc Error\n");
    completedCallback(NULL, 0, DWC_GHTTP_INSUFFICIENT_MEMORY, param);
    return DWC_GHTTP_INSUFFICIENT_MEMORY;
  }

  req = ghttpPost(url, *post, GHTTPFalse, GHTTPCompletedCallback, dwcParam);
  if (req < 0) {
    DWCi_HandleGHTTPError((DWCGHTTPResult)req);
    completedCallback(NULL, 0, (DWCGHTTPResult)req, param);
    DWCi_RemoveDWCGHTTPParamEntry(dwcParam);
  }

  dwcParam->req = req;
  ghttpSetMaxRecvTime(req, 1);
  return req;
}

int DWC_GetGHTTPDataEx(const char* url, int bufferlen, BOOL buffer_clear,
                       DWCGHTTPProgressCallback progressCallback,
                       DWCGHTTPCompletedCallback completedCallback,
                       void* param) {
  DWCGHTTPParamInit init;
  DWCGHTTPParam* dwcParam;
  char* buffer = NULL;
  GHTTPRequest req;

  DWC_Printf(DWC_REPORTFLAG_DEBUG, "DWC_GetGHTTPDataEx\n");
  if (DWCi_IsError()) {
    return DWC_GHTTP_IN_ERROR;
  }

  init.param = param;
  init.completedCallback = completedCallback;
  init.progressCallback = progressCallback;
  init.buffer_clear = buffer_clear;
  dwcParam = DWCi_AddDWCGHTTPParamEntry(&init);
  if (dwcParam == NULL) {
    DWCi_HandleGHTTPError(DWC_GHTTP_INSUFFICIENT_MEMORY);
    DWC_Printf(DWC_REPORTFLAG_DEBUG, "DWC_Alloc Error\n");
    completedCallback(NULL, 0, DWC_GHTTP_INSUFFICIENT_MEMORY, param);
    return DWC_GHTTP_INSUFFICIENT_MEMORY;
  }

  if (bufferlen > 0) {
    buffer = (char*)DWC_Alloc(DWC_ALLOCTYPE_GHTTP, bufferlen);
    if (buffer == NULL) {
      DWCi_HandleGHTTPError(DWC_GHTTP_INSUFFICIENT_MEMORY);
      DWC_Printf(DWC_REPORTFLAG_DEBUG, "DWC_Alloc Error\n");
      completedCallback(NULL, 0, DWC_GHTTP_INSUFFICIENT_MEMORY, param);
      DWCi_RemoveDWCGHTTPParamEntry(dwcParam);
      return DWC_GHTTP_INSUFFICIENT_MEMORY;
    }
    dwcParam->buffer = buffer;
  }

  if (progressCallback != NULL) {
    req = ghttpGetEx(url, NULL, buffer, bufferlen, NULL, GHTTPFalse, GHTTPFalse,
                     GHTTPProgressCallback, GHTTPCompletedCallback, dwcParam);
  } else {
    req = ghttpGetEx(url, NULL, buffer, bufferlen, NULL, GHTTPFalse, GHTTPFalse,
                     NULL, GHTTPCompletedCallback, dwcParam);
  }

  if (req < 0) {
    DWCi_HandleGHTTPError((DWCGHTTPResult)req);
    completedCallback(NULL, 0, (DWCGHTTPResult)req, param);
    if (dwcParam->buffer != NULL) {
      DWC_Free(DWC_ALLOCTYPE_GHTTP, dwcParam->buffer, 0);
    }
    DWCi_RemoveDWCGHTTPParamEntry(dwcParam);
  }

  dwcParam->req = req;
  ghttpSetMaxRecvTime(req, 1);
  return req;
}

DWCGHTTPResult DWCi_HandleGHTTPError(DWCGHTTPResult result) {
  int errorCode = -98000;
  int error = 7;

  if (result == DWC_GHTTP_SUCCESS) {
    return DWC_GHTTP_SUCCESS;
  }

  DWC_Printf(DWC_REPORTFLAG_ERROR, "Main, DWCGHTTP error %d\n", result);

  switch (result) {
  case DWC_GHTTP_FAILED_TO_OPEN_FILE:
    errorCode -= 800;
    break;
  case DWC_GHTTP_INVALID_POST:
    errorCode -= 810;
    break;
  case DWC_GHTTP_INSUFFICIENT_MEMORY:
    errorCode -= 840;
    break;
  case DWC_GHTTP_INVALID_FILE_NAME:
  case DWC_GHTTP_INVALID_BUFFER_SIZE:
  case DWC_GHTTP_INVALID_URL:
    errorCode -= 820;
    break;
  case DWC_GHTTP_UNSPECIFIED_ERROR:
    errorCode -= 830;
    break;
  case DWC_GHTTP_OUT_OF_MEMORY:
  case DWC_GHTTP_MEMORY_ERROR:
    error = 9;
    errorCode -= 1;
    break;
  case DWC_GHTTP_BUFFER_OVERFLOW:
    errorCode -= 840;
    break;
  case DWC_GHTTP_PARSE_URL_FAILED:
    errorCode -= 850;
    break;
  case DWC_GHTTP_HOST_LOOKUP_FAILED:
    errorCode -= 30;
    break;
  case DWC_GHTTP_SOCKET_FAILED:
    errorCode -= 50;
    break;
  case DWC_GHTTP_CONNECT_FAILED:
  case DWC_GHTTP_FILE_NOT_FOUND:
  case DWC_GHTTP_SERVER_ERROR:
    errorCode -= 20;
    break;
  case DWC_GHTTP_BAD_RESPONSE:
    errorCode -= 860;
    break;
  case DWC_GHTTP_REQUEST_REJECTED:
  case DWC_GHTTP_UNAUTHORIZED:
  case DWC_GHTTP_FORBIDDEN:
    errorCode -= 870;
    break;
  case DWC_GHTTP_FILE_WRITE_FAILED:
  case DWC_GHTTP_FILE_READ_FAILED:
    errorCode -= 880;
    break;
  case DWC_GHTTP_FILE_INCOMPLETE:
    errorCode -= 890;
    break;
  case DWC_GHTTP_FILE_TOO_BIG:
    errorCode -= 900;
    break;
  case DWC_GHTTP_ENCRYPTION_ERROR:
    errorCode -= 910;
    break;
  default:
    break;
  }

  DWCi_SetError(error, errorCode);
  return result;
}

void DWCi_RemoveDWCGHTTPParamEntry(DWCGHTTPParam* entry) {
  DWCGHTTPParam* cur = s_paramList;
  DWCGHTTPParam* prev;

  if (cur == NULL) {
    return;
  }

  if (cur == entry) {
    DWCGHTTPParam* next = cur->next;
    DWC_Free(DWC_ALLOCTYPE_GHTTP, cur, 0);
    s_paramList = next;
    return;
  }

  prev = cur;
  while ((cur = prev->next) != NULL) {
    if (cur != entry) {
      prev = cur;
    } else {
      prev->next = cur->next;
      DWC_Free(DWC_ALLOCTYPE_GHTTP, cur, 0);
      break;
    }
  }
}
