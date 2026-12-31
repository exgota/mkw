#include <dwc/common/dwc_error.h>
#include <dwc/common/dwc_report.h>
#include <dwc/common/dwci_error.h>
#include <gamespy/common/gsCore.h>
#include <gamespy/ghttp/ghttp.h>
#include <gamespy/sake/sake.h>
#include <rk_types.h>
#include <stdio.h>
#include <string.h>

#ifdef __MWERKS__
typedef struct __va_list_struct {
  char gpr;
  char fpr;
  char reserved[2];
  char* input_arg_area;
  char* reg_save_area;
} dwc_va_list[1];
#else
typedef __builtin_va_list dwc_va_list;
#endif

extern char lbl_802F3620[256];
extern char lbl_802F3720[256];
extern BOOL DWCi_GetLoginTicket_800D0D04(char* ticket);

typedef void (*DWCGHTTPCompletedCallback)(const char* buf, int len, int result,
                                          void* param);
typedef void (*DWCGHTTPProgressCallback)(GHTTPState state, const char* buf,
                                         int len, int bytesReceived,
                                         int totalSize, void* param);

extern BOOL DWC_InitGHTTP(const char* gamename);
extern BOOL DWC_ShutdownGHTTP(void);
extern BOOL DWC_ProcessGHTTP(void);
extern void DWC_GHTTPNewPost(GHTTPPost* post);
extern int DWC_PostGHTTPData(const char* url, GHTTPPost* post,
                             DWCGHTTPCompletedCallback completedCallback,
                             void* param);
extern int DWC_GetGHTTPDataEx(const char* url, int bufferlen, BOOL buffer_clear,
                              DWCGHTTPProgressCallback progressCallback,
                              DWCGHTTPCompletedCallback completedCallback,
                              void* param);

typedef void (*DWCGdbGetRecordsCallback)(int numRecords, SAKEField** records,
                                         void* param);
typedef void (*DWCGdbDownloadFileCallback)(const char* buf, int len,
                                           void* param);

typedef struct DWCGdbSearchCond {
  char* filter;
  char* sort;
  int offset;
  int maxRecords;
  char* targetRecordFilter;
  int surroundingRecordsCount;
  int* ownerIds;
  int numOwnerIds;
  gsi_bool cacheFlag;
} DWCGdbSearchCond;

typedef struct DWCGdbCreateReq {
  SAKECreateRecordInput input;
  int* recordId;
} DWCGdbCreateReq;

typedef struct DWCGdbDeleteReq {
  SAKEDeleteRecordInput input;
} DWCGdbDeleteReq;

typedef struct DWCGdbUpdateReq {
  SAKEUpdateRecordInput input;
} DWCGdbUpdateReq;

typedef struct DWCGdbDownloadReq {
  int ghttpReq;
  DWCGdbDownloadFileCallback callback;
} DWCGdbDownloadReq;

typedef struct DWCGdbUploadReq {
  GHTTPPost post;
  int ghttpReq;
  int* fileId;
} DWCGdbUploadReq;

typedef struct DWCGdbGetMyRecordsReq {
  SAKEGetMyRecordsInput input;
  DWCGdbGetRecordsCallback callback;
} DWCGdbGetMyRecordsReq;

typedef struct DWCGdbGetRecordLimitReq {
  SAKEGetRecordLimitInput input;
  int* limitPerOwner;
  int* numOwned;
} DWCGdbGetRecordLimitReq;

typedef struct DWCGdbGetRecordsReq {
  SAKEGetSpecificRecordsInput input;
  DWCGdbGetRecordsCallback callback;
} DWCGdbGetRecordsReq;

typedef struct DWCGdbRateReq {
  SAKERateRecordInput input;
} DWCGdbRateReq;

typedef struct DWCGdbSearchReq {
  SAKESearchForRecordsInput input;
  DWCGdbGetRecordsCallback callback;
} DWCGdbSearchReq;

typedef struct DWCGdbGetRandomReq {
  SAKEGetRandomRecordInput input;
  DWCGdbGetRecordsCallback callback;
} DWCGdbGetRandomReq;

typedef struct DWCGdbGetRecordCountReq {
  SAKEGetRecordCountInput input;
  int* count;
} DWCGdbGetRecordCountReq;

typedef union DWCGdbReq {
  DWCGdbCreateReq create;
  DWCGdbDeleteReq del;
  DWCGdbUpdateReq update;
  DWCGdbDownloadReq download;
  DWCGdbUploadReq upload;
  DWCGdbGetMyRecordsReq getMyRecords;
  DWCGdbGetRecordLimitReq getRecordLimit;
  DWCGdbGetRecordsReq getRecords;
  DWCGdbRateReq rate;
  DWCGdbSearchReq search;
  DWCGdbGetRandomReq getRandom;
  DWCGdbGetRecordCountReq getRecordCount;
} DWCGdbReq;

typedef struct DWCGdbControl {
  SAKE sake;
  int state;
  int process;
  int asyncResult;
  int bufIdx;
  DWCGdbReq req[2];
} DWCGdbControl;

static DWCGdbControl s_gdb;

static const char* s_processName[] = {
    "none",
    "initialize",
    "create record",
    "delete record",
    "update record",
    "download file",
    "upload file",
    "get my records",
    "get record limit",
    "get records",
    "rate record",
    "search records",
    "get random record",
    "get record count",
};

void DWCi_GdbPrintf(int line, const char* fmt, ...);
BOOL DWCi_GdbCheckStateForAsyncProcess(int* err);
void DWCi_GdbSakeRequestCallback(SAKE sake, SAKERequest request, SAKERequestResult result,
                 void* inputData, void* outputData, void* userData);
void DWCi_GdbGHTTPPostCallback(const char* buf, int len, int result, void* param);
void DWCi_GdbGHTTPGetCallback(const char* buf, int len, int result, void* param);
int DWCi_GdbStartRequestResultToError(SAKEStartRequestResult result, int* errType);
int DWCi_GdbRequestResultToAsyncResult(SAKERequestResult result, int* errType);

static inline void DWCi_GdbToggleBuf(void) {
  if (s_gdb.bufIdx == 0) {
    s_gdb.bufIdx = 1;
  } else {
    s_gdb.bufIdx = 0;
  }
}

static inline int DWCi_GdbConvertStartupResult(SAKEStartupResult result,
                                               int* errType) {
  switch (result) {
  case SAKEStartupResult_SUCCESS:
    *errType = 0;
    return 0;
  case SAKEStartupResult_NOT_AVAILABLE:
    *errType = 8;
    return 2;
  case SAKEStartupResult_CORE_SHUTDOWN:
    *errType = 8;
    return 3;
  case SAKEStartupResult_OUT_OF_MEMORY:
    *errType = 9;
    return 1;
  default:
    return 0x11;
  }
}

static inline int DWCi_GdbSetStartupError(SAKEStartupResult result) {
  int errType;
  int err = DWCi_GdbConvertStartupResult(result, &errType);
  if (err != 0) {
    DWCi_GdbPrintf(0x516, "DWCTblError[%d]\n", err);
    DWCi_SetError(errType, -40000 - (1 * 100 + err));
  }
  return err;
}

static inline int DWCi_GdbSetStartRequestError(int process,
                                               SAKEStartRequestResult result) {
  int errType;
  int err = DWCi_GdbStartRequestResultToError(result, &errType);
  if (err != 0) {
    DWCi_GdbPrintf(0x526, "DWCTblError[%d]\n", err);
    DWCi_SetError(errType, -40000 - (process * 100 + err));
  }
  return err;
}

static inline int DWCi_GdbSetAsyncError(int process, SAKERequestResult result) {
  int errType;
  int asyncRes = DWCi_GdbRequestResultToAsyncResult(result, &errType);
  if (asyncRes != 1) {
    DWCi_GdbPrintf(0x590, "DWCTblAsyncResult[%d]\n", asyncRes);
    DWCi_SetError(errType, -40000 - (process * 100 + 50 + asyncRes));
  }
  return asyncRes;
}

static inline int DWCi_GdbConvertFileResult(SAKEFileResult result,
                                            int* errType) {
  *errType = 0x14;
  switch (result) {
  case SAKEFileResult_SUCCESS:
    *errType = 0;
    return 1;
  case SAKEFileResult_BAD_HTTP_METHOD:
    return 0x17;
  case SAKEFileResult_BAD_FILE_COUNT:
    return 0x18;
  case SAKEFileResult_MISSING_PARAMETER:
    return 0x19;
  case SAKEFileResult_FILE_NOT_FOUND:
    return 0x1A;
  case SAKEFileResult_FILE_TOO_LARGE:
    return 0x1B;
  case SAKEFileResult_SERVER_ERROR:
    return 0x1F;
  case SAKEFileResult_UNKNOWN_ERROR:
    return 0x1C;
  default:
    return 0x1C;
  }
}

static inline int DWCi_GdbSetFileError(int process, SAKEFileResult result) {
  int errType;
  int asyncRes = DWCi_GdbConvertFileResult(result, &errType);
  if (asyncRes != 1) {
    DWCi_GdbPrintf(0x5A0, "DWCTblAsyncResult[%d]\n", asyncRes);
    DWCi_SetError(errType, -40000 - (process * 100 + 50 + asyncRes));
  }
  return asyncRes;
}

int DWC_GdbInitialize(int gameId, const void* loginData, BOOL secure) {
  char loginTicket[32];
  char downloadUrl[SAKE_MAX_URL_LENGTH];
  char uploadUrl[SAKE_MAX_URL_LENGTH];
  SAKEStartupResult result;

  if (s_gdb.state != 0) {
    return 0x12;
  }

  if (!DWCi_GetLoginTicket_800D0D04(loginTicket)) {
    DWCi_GdbPrintf(0xEA, "DWCi_GetLoginTicket failed.\n");
    DWCi_SetError(8, -40104);
    return 4;
  }

  gsCoreInitialize();
  result = sakeStartup(&s_gdb.sake);
  if (result != SAKEStartupResult_SUCCESS) {
    DWCi_GdbPrintf(0xF6, "sakeStartup failed.[%d]\n", result);
    gsCoreShutdown();
    gsCoreThink(0);
    if (gsCoreIsShutdown() != GSCore_SHUTDOWN_COMPLETE) {
      gsCoreThink(0);
    }
    return DWCi_GdbSetStartupError(result);
  }

  sakeSetGame(s_gdb.sake, lbl_802F3620, gameId, lbl_802F3720);
  sakeSetProfile(s_gdb.sake, *(const int*)((const u8*)loginData + 0x1C),
                 loginTicket);

  if (secure) {
    snprintf(sakeiSoapUrl, SAKE_MAX_URL_LENGTH,
             "https://%s.sake.gs.nintendowifi.net/SakeStorageServer/"
             "StorageServer.asmx",
             lbl_802F3620);
    snprintf(uploadUrl, SAKE_MAX_URL_LENGTH,
             "https://%s.sake.gs.nintendowifi.net/SakeFileServer/upload.aspx",
             lbl_802F3620);
    snprintf(downloadUrl, SAKE_MAX_URL_LENGTH,
             "https://%s.sake.gs.nintendowifi.net/SakeFileServer/download.aspx",
             lbl_802F3620);
  } else {
    memset(sakeiSoapUrl, 0, SAKE_MAX_URL_LENGTH);
    memset(uploadUrl, 0, SAKE_MAX_URL_LENGTH);
    memset(downloadUrl, 0, SAKE_MAX_URL_LENGTH);
  }

  sakeSetFileUploadURL(s_gdb.sake, uploadUrl);
  sakeSetFileDownloadURL(s_gdb.sake, downloadUrl);
  DWC_InitGHTTP(NULL);

  s_gdb.state = 1;
  s_gdb.asyncResult = 0;
  s_gdb.process = 0;
  s_gdb.bufIdx = 0;
  return 0;
}

int DWC_GdbShutdown(void) {
  if (s_gdb.state == 0) {
    DWCi_GdbPrintf(0x118, "not initialized.\n");
    return 0x13;
  }

  s_gdb.state = 0;
  DWC_ShutdownGHTTP();
  sakeShutdown(s_gdb.sake);
  gsCoreShutdown();
  gsCoreThink(0);
  if (gsCoreIsShutdown() != GSCore_SHUTDOWN_COMPLETE) {
    gsCoreThink(0);
  }
  return 0;
}

void DWC_GdbProcess(void) {
  if (gsCoreIsShutdown() != GSCore_SHUTDOWN_COMPLETE) {
    gsCoreThink(0);
  }
  DWC_ProcessGHTTP();
}

int DWC_GdbGetState(void) {
  if (DWCi_IsError()) {
    return 3;
  }
  return s_gdb.state;
}

int DWC_GdbCreateRecordAsync(const char* table, SAKEField* fields, int numFields,
                int* recordId) {
  int err;
  DWCGdbCreateReq* req;

  if (DWCi_GdbCheckStateForAsyncProcess(&err)) {
    return err;
  }

  DWCi_GdbToggleBuf();
  req = &s_gdb.req[s_gdb.bufIdx].create;
  req->input.mTableId = (char*)table;
  req->input.mFields = fields;
  req->input.mNumFields = numFields;
  req->recordId = recordId;

  if (sakeCreateRecord(s_gdb.sake, &req->input, DWCi_GdbSakeRequestCallback, NULL) == NULL) {
    SAKEStartRequestResult res = sakeGetStartRequestResult(s_gdb.sake);
    DWCi_GdbPrintf(0x179, "sakeCreateRecord failed.[%d]\n", res);
    return DWCi_GdbSetStartRequestError(2, res);
  }

  s_gdb.state = 2;
  s_gdb.process = 2;
  s_gdb.asyncResult = 0;
  return 0;
}

int DWC_GdbDeleteRecordAsync(const char* table, int recordId) {
  int err;
  DWCGdbDeleteReq* req;

  if (DWCi_GdbCheckStateForAsyncProcess(&err)) {
    return err;
  }

  DWCi_GdbToggleBuf();
  req = &s_gdb.req[s_gdb.bufIdx].del;
  req->input.mTableId = (char*)table;
  req->input.mRecordId = recordId;

  if (sakeDeleteRecord(s_gdb.sake, &req->input, DWCi_GdbSakeRequestCallback, NULL) == NULL) {
    SAKEStartRequestResult res = sakeGetStartRequestResult(s_gdb.sake);
    DWCi_GdbPrintf(0x1A0, "sakeDeleteRecord failed.[%d]\n", res);
    return DWCi_GdbSetStartRequestError(3, res);
  }

  s_gdb.state = 2;
  s_gdb.process = 3;
  s_gdb.asyncResult = 0;
  return 0;
}

int DWC_GdbUpdateRecordAsync(const char* table, int recordId, SAKEField* fields,
                int numFields) {
  int err;
  DWCGdbUpdateReq* req;

  if (DWCi_GdbCheckStateForAsyncProcess(&err)) {
    return err;
  }

  DWCi_GdbToggleBuf();
  req = &s_gdb.req[s_gdb.bufIdx].update;
  req->input.mTableId = (char*)table;
  req->input.mRecordId = recordId;
  req->input.mFields = fields;
  req->input.mNumFields = numFields;

  if (sakeUpdateRecord(s_gdb.sake, &req->input, DWCi_GdbSakeRequestCallback, NULL) == NULL) {
    SAKEStartRequestResult res = sakeGetStartRequestResult(s_gdb.sake);
    DWCi_GdbPrintf(0x1CE, "sakeUpdateRecord failed.[%d]\n", res);
    return DWCi_GdbSetStartRequestError(4, res);
  }

  s_gdb.state = 2;
  s_gdb.process = 4;
  s_gdb.asyncResult = 0;
  return 0;
}

int DWC_GdbDownloadFileAsync(int fileId, u32 size, BOOL bufferClear,
                DWCGdbDownloadFileCallback callback, void* param) {
  int err;
  DWCGdbDownloadReq* req;
  char url[SAKE_MAX_URL_LENGTH];

  if (DWCi_GdbCheckStateForAsyncProcess(&err)) {
    return err;
  }

  DWCi_GdbToggleBuf();
  req = &s_gdb.req[s_gdb.bufIdx].download;
  req->callback = callback;

  if (!sakeGetFileDownloadURL(s_gdb.sake, fileId, url)) {
    DWCi_GdbPrintf(0x1FB, "sakeGetFileDownloadURL failed.\n");
    return DWCi_GdbSetStartRequestError(5, SAKEStartRequestResult_UNKNOWN_ERROR);
  }

  req->ghttpReq =
      DWC_GetGHTTPDataEx(url, size == 0 ? 0 : (int)(size + 0x800), bufferClear,
                         NULL, DWCi_GdbGHTTPGetCallback, param);
  if (req->ghttpReq < 0) {
    DWCi_GdbPrintf(0x206, "DWC_GetGHTTPDataEx failed.[%d]\n", req->ghttpReq);
    return 0x15;
  }

  s_gdb.state = 2;
  s_gdb.process = 5;
  s_gdb.asyncResult = 0;
  return 0;
}

int DWC_GdbUploadFileAsync(const void* data, int size, const char* name,
                           const char* fileName, int* fileId) {
  int err;
  DWCGdbUploadReq* req;
  char url[SAKE_MAX_URL_LENGTH];

  if (DWCi_GdbCheckStateForAsyncProcess(&err)) {
    return err;
  }

  DWCi_GdbToggleBuf();
  req = &s_gdb.req[s_gdb.bufIdx].upload;
  req->fileId = fileId;

  if (!sakeGetFileUploadURL(s_gdb.sake, url)) {
    DWCi_GdbPrintf(0x230, "sakeGetFileUploadURL failed.\n");
    return DWCi_GdbSetStartRequestError(6, SAKEStartRequestResult_UNKNOWN_ERROR);
  }

  DWC_GHTTPNewPost(&req->post);
  if (req->post == NULL) {
    DWCi_GdbPrintf(0x238, "DWC_GHTTPNewPost failed.\n");
    return 0x15;
  }

  if (!ghttpPostAddFileFromMemory(req->post, name, (const char*)data, size,
                                  fileName, NULL)) {
    DWCi_GdbPrintf(0x240, "ghttpPostAddFileFromMemory failed.\n");
    return 0x15;
  }

  req->ghttpReq = DWC_PostGHTTPData(url, &req->post, DWCi_GdbGHTTPPostCallback, NULL);
  if (req->ghttpReq < 0) {
    DWCi_GdbPrintf(0x248, "DWC_PostGHTTPData failed.[%d]\n", req->ghttpReq);
    return 0x15;
  }

  s_gdb.state = 2;
  s_gdb.process = 6;
  s_gdb.asyncResult = 0;
  return 0;
}

int DWC_GdbGetMyRecordsAsync(const char* table, const char** fieldNames, int numFields,
                DWCGdbGetRecordsCallback callback, void* param) {
  int err;
  DWCGdbGetMyRecordsReq* req;

  if (DWCi_GdbCheckStateForAsyncProcess(&err)) {
    return err;
  }

  DWCi_GdbToggleBuf();
  req = &s_gdb.req[s_gdb.bufIdx].getMyRecords;
  req->input.mTableId = (char*)table;
  req->input.mFieldNames = (char**)fieldNames;
  req->input.mNumFields = numFields;
  req->callback = callback;

  if (sakeGetMyRecords(s_gdb.sake, &req->input, DWCi_GdbSakeRequestCallback, param) == NULL) {
    SAKEStartRequestResult res = sakeGetStartRequestResult(s_gdb.sake);
    DWCi_GdbPrintf(0x272, "sakeGetMyRecords failed.[%d]\n", res);
    return DWCi_GdbSetStartRequestError(7, res);
  }

  s_gdb.state = 2;
  s_gdb.process = 7;
  s_gdb.asyncResult = 0;
  return 0;
}

int DWC_GdbGetRecordLimitAsync(const char* table, int* limitPerOwner,
                               int* numOwned) {
  int err;
  DWCGdbGetRecordLimitReq* req;

  if (DWCi_GdbCheckStateForAsyncProcess(&err)) {
    return err;
  }

  DWCi_GdbToggleBuf();
  req = &s_gdb.req[s_gdb.bufIdx].getRecordLimit;
  req->input.mTableId = (char*)table;
  req->limitPerOwner = limitPerOwner;
  req->numOwned = numOwned;

  if (sakeGetRecordLimit(s_gdb.sake, &req->input, DWCi_GdbSakeRequestCallback, NULL) == NULL) {
    SAKEStartRequestResult res = sakeGetStartRequestResult(s_gdb.sake);
    DWCi_GdbPrintf(0x2A0, "sakeGetRecordLimit failed.[%d]\n", res);
    return DWCi_GdbSetStartRequestError(8, res);
  }

  s_gdb.state = 2;
  s_gdb.process = 8;
  s_gdb.asyncResult = 0;
  return 0;
}

int DWC_GdbGetRecordsAsync(const char* table, int* recordIds, int numRecordIds,
                           const char** fieldNames, int numFields,
                           DWCGdbGetRecordsCallback callback, void* param) {
  int err;
  DWCGdbGetRecordsReq* req;

  if (DWCi_GdbCheckStateForAsyncProcess(&err)) {
    return err;
  }

  DWCi_GdbToggleBuf();
  req = &s_gdb.req[s_gdb.bufIdx].getRecords;
  req->input.mTableId = (char*)table;
  req->input.mRecordIds = recordIds;
  req->input.mNumRecordIds = numRecordIds;
  req->input.mFieldNames = (char**)fieldNames;
  req->input.mNumFields = numFields;
  req->callback = callback;

  if (sakeGetSpecificRecords(s_gdb.sake, &req->input, DWCi_GdbSakeRequestCallback, param) ==
      NULL) {
    SAKEStartRequestResult res = sakeGetStartRequestResult(s_gdb.sake);
    DWCi_GdbPrintf(0x2D0, "sakeGetSpecificRecords failed.[%d]\n", res);
    return DWCi_GdbSetStartRequestError(9, res);
  }

  s_gdb.state = 2;
  s_gdb.process = 9;
  s_gdb.asyncResult = 0;
  return 0;
}

int DWC_GdbRateRecordAsync(const char* table, int recordId, u8 rating) {
  int err;
  DWCGdbRateReq* req;

  if (DWCi_GdbCheckStateForAsyncProcess(&err)) {
    return err;
  }

  DWCi_GdbToggleBuf();
  req = &s_gdb.req[s_gdb.bufIdx].rate;
  req->input.mTableId = (char*)table;
  req->input.mRecordId = recordId;
  req->input.mRating = rating;

  if (sakeRateRecord(s_gdb.sake, &req->input, DWCi_GdbSakeRequestCallback, NULL) == NULL) {
    SAKEStartRequestResult res = sakeGetStartRequestResult(s_gdb.sake);
    DWCi_GdbPrintf(0x300, "sakeRateRecord failed.[%d]\n", res);
    return DWCi_GdbSetStartRequestError(10, res);
  }

  s_gdb.state = 2;
  s_gdb.process = 10;
  s_gdb.asyncResult = 0;
  return 0;
}

int DWC_GdbSearchRecordsAsync(const char* table, const char** fieldNames, int numFields,
                const DWCGdbSearchCond* cond, DWCGdbGetRecordsCallback callback,
                void* param) {
  int err;
  DWCGdbSearchReq* req;

  if (DWCi_GdbCheckStateForAsyncProcess(&err)) {
    return err;
  }

  DWCi_GdbToggleBuf();
  req = &s_gdb.req[s_gdb.bufIdx].search;
  req->input.mTableId = (char*)table;
  req->input.mFieldNames = (char**)fieldNames;
  req->input.mNumFields = numFields;
  req->input.mFilter = cond->filter;
  req->input.mSort = cond->sort;
  req->input.mOffset = cond->offset;
  req->input.mMaxRecords = cond->maxRecords;
  req->input.mTargetRecordFilter = cond->targetRecordFilter;
  req->input.mSurroundingRecordsCount = cond->surroundingRecordsCount;
  req->input.mOwnerIds = cond->ownerIds;
  req->input.mNumOwnerIds = cond->numOwnerIds;
  req->input.mCacheFlag = cond->cacheFlag;
  req->callback = callback;

  if (sakeSearchForRecords(s_gdb.sake, &req->input, DWCi_GdbSakeRequestCallback, param) ==
      NULL) {
    SAKEStartRequestResult res = sakeGetStartRequestResult(s_gdb.sake);
    DWCi_GdbPrintf(0x330, "sakeSearchForRecords failed.[%d]\n", res);
    return DWCi_GdbSetStartRequestError(11, res);
  }

  s_gdb.state = 2;
  s_gdb.process = 11;
  s_gdb.asyncResult = 0;
  return 0;
}

int DWC_GdbGetRandomRecordAsync(const char* table, const char** fieldNames,
                                int numFields, const char* filter,
                                DWCGdbGetRecordsCallback callback,
                                void* param) {
  int err;
  DWCGdbGetRandomReq* req;

  if (DWCi_GdbCheckStateForAsyncProcess(&err)) {
    return err;
  }

  DWCi_GdbToggleBuf();
  req = &s_gdb.req[s_gdb.bufIdx].getRandom;
  req->input.mTableId = (char*)table;
  req->input.mFieldNames = (char**)fieldNames;
  req->input.mNumFields = numFields;
  req->input.mFilter = (char*)filter;
  req->callback = callback;

  if (sakeGetRandomRecord(s_gdb.sake, &req->input, DWCi_GdbSakeRequestCallback, param) ==
      NULL) {
    SAKEStartRequestResult res = sakeGetStartRequestResult(s_gdb.sake);
    DWCi_GdbPrintf(0x360, "sakeGetRandomRecord failed.[%d]\n", res);
    return DWCi_GdbSetStartRequestError(12, res);
  }

  s_gdb.state = 2;
  s_gdb.process = 12;
  s_gdb.asyncResult = 0;
  return 0;
}

int DWC_GdbGetRecordCountAsync(const char* table, const char* filter,
                               gsi_bool cacheFlag, int* count) {
  int err;
  DWCGdbGetRecordCountReq* req;

  if (DWCi_GdbCheckStateForAsyncProcess(&err)) {
    return err;
  }

  DWCi_GdbToggleBuf();
  req = &s_gdb.req[s_gdb.bufIdx].getRecordCount;
  req->input.mTableId = (char*)table;
  req->input.mFilter = (char*)filter;
  req->input.mCacheFlag = cacheFlag;
  req->count = count;

  if (sakeGetRecordCount(s_gdb.sake, &req->input, DWCi_GdbSakeRequestCallback, NULL) == NULL) {
    SAKEStartRequestResult res = sakeGetStartRequestResult(s_gdb.sake);
    DWCi_GdbPrintf(0x390, "sakeGetRecordCount failed.[%d]\n", res);
    return DWCi_GdbSetStartRequestError(13, res);
  }

  s_gdb.state = 2;
  s_gdb.process = 13;
  s_gdb.asyncResult = 0;
  return 0;
}

int DWCi_GdbGetFileResultError(int process, SAKEFileResult result, int* outErrCode) {
  int errType;
  int asyncRes = DWCi_GdbConvertFileResult(result, &errType);
  if (errType != 0 && outErrCode != NULL) {
    *outErrCode = -40000 - (process * 100 + 50 + asyncRes);
  }
  return errType;
}

void DWCi_GdbPrintf(int line, const char* fmt, ...) {
  char buf[256];
  dwc_va_list args;
  int len;

  len = snprintf(buf, sizeof(buf), "Tbl[%d]> ", line);
#ifdef __MWERKS__
  __builtin_va_info(&args);
  vsnprintf(buf + len, sizeof(buf) - len, fmt, (va_list)args);
#else
  __builtin_va_start(args, fmt);
  vsnprintf(buf + len, sizeof(buf) - len, fmt, args);
  __builtin_va_end(args);
#endif
  DWC_Printf(DWC_REPORTFLAG_UTIL, buf);
}

BOOL DWCi_GdbCheckStateForAsyncProcess(int* err) {
  if (DWCi_IsError()) {
    DWCi_GdbPrintf(0x3E2, "in dwc error.[%d]\n", DWC_GetLastError(NULL));
    if (err != NULL) {
      *err = 0x16;
    }
    return TRUE;
  }

  switch (s_gdb.state) {
  case 0:
    DWCi_GdbPrintf(0x3E9, "not initialized.\n");
    if (err != NULL) {
      *err = 0x13;
    }
    return TRUE;
  case 2:
    DWCi_GdbPrintf(0x3EE, "in async process.\n");
    if (err != NULL) {
      *err = 0x14;
    }
    return TRUE;
  default:
    return FALSE;
  }
}

void DWCi_GdbSakeRequestCallback(SAKE sake, SAKERequest request, SAKERequestResult result,
                 void* inputData, void* outputData, void* userData) {
  int process = s_gdb.process;
  (void)sake;
  (void)request;
  (void)inputData;

  if (s_gdb.state != 2) {
    return;
  }

  if (result != SAKERequestResult_SUCCESS) {
    int asyncRes;
    DWCi_GdbPrintf(0x411, "%s failed.[%d]\n", s_processName[process], result);
    asyncRes = DWCi_GdbSetAsyncError(s_gdb.process, result);
    s_gdb.asyncResult = asyncRes;
    s_gdb.state = 1;
    s_gdb.process = 0;
    return;
  }

  s_gdb.asyncResult = 1;
  s_gdb.state = 1;
  s_gdb.process = 0;

  switch (process) {
  case 2: {
    DWCGdbCreateReq* req = &s_gdb.req[s_gdb.bufIdx].create;
    *req->recordId = ((SAKECreateRecordOutput*)outputData)->mRecordId;
    DWCi_GdbPrintf(0x425, "%s[table=>%s field_num=>%d record_id=>%d].\n",
                s_processName[process], req->input.mTableId,
                req->input.mNumFields, *req->recordId);
    break;
  }
  case 3: {
    DWCGdbDeleteReq* req = &s_gdb.req[s_gdb.bufIdx].del;
    DWCi_GdbPrintf(0x42E, "%s[table=>%s record_id=>%d].\n", s_processName[process],
                req->input.mTableId, req->input.mRecordId);
    break;
  }
  case 4: {
    DWCGdbUpdateReq* req = &s_gdb.req[s_gdb.bufIdx].update;
    DWCi_GdbPrintf(0x438, "%s[table=>%s record_id=>%d field_num=>%d].\n",
                s_processName[process], req->input.mTableId,
                req->input.mRecordId, req->input.mNumFields);
    break;
  }
  case 7: {
    DWCGdbGetMyRecordsReq* req = &s_gdb.req[s_gdb.bufIdx].getMyRecords;
    SAKEGetMyRecordsOutput* out = (SAKEGetMyRecordsOutput*)outputData;
    DWCi_GdbPrintf(0x441, "%s[record_num=>%d].\n", s_processName[process],
                out->mNumRecords);
    req->callback(out->mNumRecords, out->mRecords, userData);
    break;
  }
  case 8: {
    DWCGdbGetRecordLimitReq* req = &s_gdb.req[s_gdb.bufIdx].getRecordLimit;
    SAKEGetRecordLimitOutput* out = (SAKEGetRecordLimitOutput*)outputData;
    *req->limitPerOwner = out->mLimitPerOwner;
    *req->numOwned = out->mNumOwned;
    DWCi_GdbPrintf(0x44E, "%s[table=>%s limit_num=>%d owned_num=>%d].\n",
                s_processName[process], req->input.mTableId,
                *req->limitPerOwner, *req->numOwned);
    break;
  }
  case 9: {
    DWCGdbGetRecordsReq* req = &s_gdb.req[s_gdb.bufIdx].getRecords;
    SAKEGetSpecificRecordsOutput* out =
        (SAKEGetSpecificRecordsOutput*)outputData;
    DWCi_GdbPrintf(0x457, "%s[record_num=>%d].\n", s_processName[process],
                out->mNumRecords);
    req->callback(out->mNumRecords, out->mRecords, userData);
    break;
  }
  case 10: {
    DWCGdbRateReq* req = &s_gdb.req[s_gdb.bufIdx].rate;
    DWCi_GdbPrintf(0x462, "%s[table=>%s record_id=>%d rating=>%d].\n",
                s_processName[process], req->input.mTableId,
                req->input.mRecordId, req->input.mRating);
    break;
  }
  case 11: {
    DWCGdbSearchReq* req = &s_gdb.req[s_gdb.bufIdx].search;
    SAKESearchForRecordsOutput* out = (SAKESearchForRecordsOutput*)outputData;
    DWCi_GdbPrintf(0x46B, "%s[record_num=>%d].\n", s_processName[process],
                out->mNumRecords);
    req->callback(out->mNumRecords, out->mRecords, userData);
    break;
  }
  case 12: {
    DWCGdbGetRandomReq* req = &s_gdb.req[s_gdb.bufIdx].getRandom;
    SAKEGetRandomRecordOutput* out = (SAKEGetRandomRecordOutput*)outputData;
    if (out->mRecord != NULL) {
      DWCi_GdbPrintf(0x474, "%s[record_num=>1].\n", s_processName[process]);
      req->callback(1, &out->mRecord, userData);
    } else {
      DWCi_GdbPrintf(0x477, "%s[record_num=>0].\n", s_processName[process]);
      req->callback(0, NULL, userData);
    }
    break;
  }
  case 13: {
    DWCGdbGetRecordCountReq* req = &s_gdb.req[s_gdb.bufIdx].getRecordCount;
    SAKEGetRecordCountOutput* out = (SAKEGetRecordCountOutput*)outputData;
    *req->count = out->mCount;
    DWCi_GdbPrintf(0x480, "%s[count=>%d].\n", s_processName[process], *req->count);
    break;
  }
  default:
    DWCi_GdbPrintf(0x486, "illegal process[%d].\n", process);
    break;
  }
}

void DWCi_GdbGHTTPPostCallback(const char* buf, int len, int result, void* param) {
  DWCGdbUploadReq* req;
  SAKEFileResult fileResult;
  (void)buf;
  (void)len;
  (void)param;

  s_gdb.state = 1;
  s_gdb.process = 0;

  if (result != 0) {
    DWCi_GdbPrintf(0x498, "file upload failed.[%d]\n", result);
    s_gdb.asyncResult = 0x1D;
    return;
  }

  req = &s_gdb.req[s_gdb.bufIdx].upload;
  if (!sakeGetFileResultFromHeaders(ghttpGetHeaders(req->ghttpReq),
                                    &fileResult)) {
    DWCi_GdbPrintf(0x4A1, "failed to find Sake-File-Result header\n");
    s_gdb.asyncResult =
        DWCi_GdbSetAsyncError(6, SAKERequestResult_UNKNOWN_ERROR);
    return;
  }

  if (fileResult != SAKEFileResult_SUCCESS) {
    DWCi_GdbPrintf(0x4A7, "failed to upload file. Sake-File-Result[%d]\n",
                fileResult);
    s_gdb.asyncResult = DWCi_GdbSetFileError(6, fileResult);
    return;
  }

  if (!sakeGetFileIdFromHeaders(ghttpGetHeaders(req->ghttpReq), req->fileId)) {
    DWCi_GdbPrintf(0x4AD, "unable to parse Sake-File-Id header\n");
    s_gdb.asyncResult =
        DWCi_GdbSetAsyncError(6, SAKERequestResult_UNKNOWN_ERROR);
    return;
  }

  s_gdb.asyncResult = 1;
}

void DWCi_GdbGHTTPGetCallback(const char* buf, int len, int result, void* param) {
  DWCGdbDownloadReq* req;
  if (result != 0) {
    DWCi_GdbPrintf(0x4BA, "file download failed.[%d]\n", result);
    s_gdb.state = 1;
    s_gdb.process = 0;
    s_gdb.asyncResult = 0x1D;
    return;
  }

  req = &s_gdb.req[s_gdb.bufIdx].download;
  s_gdb.state = 1;
  s_gdb.process = 0;
  s_gdb.asyncResult = 1;
  req->callback(buf, len, param);
}

int DWCi_GdbStartRequestResultToError(SAKEStartRequestResult result, int* errType) {
  *errType = 0x14;
  switch (result) {
  case SAKEStartRequestResult_SUCCESS:
    *errType = 0;
    return 0;
  case SAKEStartRequestResult_NOT_AUTHENTICATED:
    return 5;
  case SAKEStartRequestResult_OUT_OF_MEMORY:
    *errType = 9;
    return 1;
  case SAKEStartRequestResult_BAD_INPUT:
    return 6;
  case SAKEStartRequestResult_BAD_TABLEID:
    return 7;
  case SAKEStartRequestResult_BAD_FIELDS:
    return 8;
  case SAKEStartRequestResult_BAD_NUM_FIELDS:
    return 9;
  case SAKEStartRequestResult_BAD_FIELD_NAME:
    return 10;
  case SAKEStartRequestResult_BAD_FIELD_TYPE:
    return 11;
  case SAKEStartRequestResult_BAD_FIELD_VALUE:
    return 12;
  case SAKEStartRequestResult_BAD_OFFSET:
    return 13;
  case SAKEStartRequestResult_BAD_MAX:
    return 14;
  case SAKEStartRequestResult_BAD_RECORDIDS:
    return 15;
  case SAKEStartRequestResult_BAD_NUM_RECORDIDS:
    return 16;
  case SAKEStartRequestResult_UNKNOWN_ERROR:
    return 17;
  default:
    return 17;
  }
}

int DWCi_GdbRequestResultToAsyncResult(SAKERequestResult result, int* errType) {
  *errType = 0x14;
  switch (result) {
  case SAKERequestResult_SUCCESS:
    *errType = 0;
    return 1;
  case SAKERequestResult_SECRET_KEY_INVALID:
    return 2;
  case SAKERequestResult_SERVICE_DISABLED:
    return 3;
  case SAKERequestResult_CONNECTION_TIMEOUT:
    return 4;
  case SAKERequestResult_CONNECTION_ERROR:
    return 5;
  case SAKERequestResult_MALFORMED_RESPONSE:
    return 6;
  case SAKERequestResult_OUT_OF_MEMORY:
    *errType = 9;
    return 7;
  case SAKERequestResult_DATABASE_UNAVAILABLE:
    return 8;
  case SAKERequestResult_LOGIN_TICKET_INVALID:
    return 9;
  case SAKERequestResult_LOGIN_TICKET_EXPIRED:
    return 10;
  case SAKERequestResult_TABLE_NOT_FOUND:
    return 11;
  case SAKERequestResult_RECORD_NOT_FOUND:
    return 12;
  case SAKERequestResult_FIELD_NOT_FOUND:
    return 13;
  case SAKERequestResult_FIELD_TYPE_INVALID:
    return 14;
  case SAKERequestResult_NO_PERMISSION:
    return 15;
  case SAKERequestResult_RECORD_LIMIT_REACHED:
    return 16;
  case SAKERequestResult_ALREADY_RATED:
    return 17;
  case SAKERequestResult_NOT_RATEABLE:
    return 18;
  case SAKERequestResult_NOT_OWNED:
    return 19;
  case SAKERequestResult_FILTER_INVALID:
    return 20;
  case SAKERequestResult_SORT_INVALID:
    return 21;
  case SAKERequestResult_TARGET_FILTER_INVALID:
    return 30;
  case SAKERequestResult_UNKNOWN_ERROR:
    return 22;
  default:
    return 22;
  }
}
