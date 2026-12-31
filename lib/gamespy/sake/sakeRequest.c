///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
#include "sakeRequest.h"
#include "sakeRequestInternal.h"

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
const char* GSI_SAKE_SERVICE_NAMESPACES[GSI_SAKE_SERVICE_NAMESPACE_COUNT] = {
    GSI_SAKE_SERVICE_NAMESPACE "=\"" GSI_SAKE_SERVICE_NAMESPACE_URL "\""};

char sakeiSoapUrl[SAKE_MAX_URL_LENGTH];

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
SAKERequest SAKE_CALL sakeiInitRequest(SAKE sake, SAKEIRequestType type,
                                       void* input,
                                       SAKERequestCallback callback,
                                       void* userData) {
  SAKERequest request;

  GS_ASSERT(sake);

  // init the start request result to success
  sake->mStartRequestResult = SAKEStartRequestResult_SUCCESS;

  // check for input
  if (!input) {
    sake->mStartRequestResult = SAKEStartRequestResult_BAD_INPUT;
    return NULL;
  }

  // check for authentication
  if (gsi_is_false(sake->mIsGameAuthenticated) ||
      gsi_is_false(sake->mIsProfileAuthenticated)) {
    sake->mStartRequestResult = SAKEStartRequestResult_NOT_AUTHENTICATED;
    return NULL;
  }

  // allocate memory for the request object
  request = (SAKERequest)gsimalloc(sizeof(SAKERequestInternal));
  if (!request) {
    sake->mStartRequestResult = SAKEStartRequestResult_OUT_OF_MEMORY;
    return NULL;
  }

  // init the request object
  memset(request, 0, sizeof(SAKERequestInternal));
  request->mSake = sake;
  request->mType = type;
  request->mInput = input;
  request->mCallback = callback;
  request->mUserData = userData;

  return request;
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void SAKE_CALL sakeiFreeRequest(SAKERequest request) {
  GS_ASSERT(request);

  // free the request
  gsifree(request);
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
static inline SAKERequestResult SAKE_CALL
sakeiCheckHttpResult(GHTTPResult httpResult) {
  switch (httpResult) {
  case GHTTPSuccess:
    return SAKERequestResult_SUCCESS;
  case GHTTPOutOfMemory:
    return SAKERequestResult_OUT_OF_MEMORY;
  default:
    return SAKERequestResult_CONNECTION_ERROR;
  }
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
SAKERequestResult SAKE_CALL sakeiCheckSakeResult(const char* sakeResult) {
  if (strcmp(sakeResult, "Success") == 0)
    return SAKERequestResult_SUCCESS;
  if (strcmp(sakeResult, "SecretKeyInvalid") == 0)
    return SAKERequestResult_SECRET_KEY_INVALID;
  if (strcmp(sakeResult, "ServiceDisabled") == 0)
    return SAKERequestResult_SERVICE_DISABLED;
  if (strcmp(sakeResult, "DatabaseUnavailable") == 0)
    return SAKERequestResult_DATABASE_UNAVAILABLE;
  if (strcmp(sakeResult, "LoginTicketInvalid") == 0)
    return SAKERequestResult_LOGIN_TICKET_INVALID;
  if (strcmp(sakeResult, "LoginTicketExpired") == 0)
    return SAKERequestResult_LOGIN_TICKET_EXPIRED;
  if (strcmp(sakeResult, "TableNotFound") == 0)
    return SAKERequestResult_TABLE_NOT_FOUND;
  if (strcmp(sakeResult, "RecordNotFound") == 0)
    return SAKERequestResult_RECORD_NOT_FOUND;
  if (strcmp(sakeResult, "FieldNotFound") == 0)
    return SAKERequestResult_FIELD_NOT_FOUND;
  if (strcmp(sakeResult, "FieldTypeInvalid") == 0)
    return SAKERequestResult_FIELD_TYPE_INVALID;
  if (strcmp(sakeResult, "NoPermission") == 0)
    return SAKERequestResult_NO_PERMISSION;
  if (strcmp(sakeResult, "RecordLimitReached") == 0)
    return SAKERequestResult_RECORD_LIMIT_REACHED;
  if (strcmp(sakeResult, "AlreadyRated") == 0)
    return SAKERequestResult_ALREADY_RATED;
  if (strcmp(sakeResult, "NotRateable") == 0)
    return SAKERequestResult_NOT_RATEABLE;
  if (strcmp(sakeResult, "NotOwned") == 0)
    return SAKERequestResult_NOT_OWNED;
  if (strcmp(sakeResult, "FilterInvalid") == 0)
    return SAKERequestResult_FILTER_INVALID;
  if (strcmp(sakeResult, "SortInvalid") == 0)
    return SAKERequestResult_SORT_INVALID;
  if (strcmp(sakeResult, "TargetFilterInvalid") == 0)
    return SAKERequestResult_TARGET_FILTER_INVALID;
  return SAKERequestResult_UNKNOWN_ERROR;
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void sakeiSoapCallback(GHTTPResult httpResult, GSXmlStreamWriter requestData,
                       GSXmlStreamReader responseData, void* userData) {
  SAKERequest request = (SAKERequest)userData;
  void* outputData = NULL;
  SAKERequestResult result;

  // sanity check
  if (!request || !request->mSake || !request->mInfo)
    return;

  // check the http result
  result = sakeiCheckHttpResult(httpResult);
  if (result == SAKERequestResult_SUCCESS) {
    char resultString[32];

    // move to the response element
    if (gsi_is_false(gsXmlMoveToStart(responseData)) ||
        gsi_is_false(
            gsXmlMoveToNext(responseData, request->mInfo->mResponseTag)) ||
        gsi_is_false(gsXmlReadChildAsStringNT(
            responseData, request->mInfo->mResultTag, resultString,
            sizeof(resultString)))) {
      // couldn't find the result
      result = SAKERequestResult_MALFORMED_RESPONSE;
    } else {
      // check the sake result
      result = sakeiCheckSakeResult(resultString);
      if (result == SAKERequestResult_SUCCESS) {
        // allocate memory for the output if needed
        if (request->mInfo->mSakeOutputSize != 0) {
          request->mOutput = gsimalloc(request->mInfo->mSakeOutputSize);
          if (request->mOutput) {
            // process the response
            request->mSoapResponse = responseData;
            result = request->mInfo->mProcessSoapResponseFunc(request);
            if (result == SAKERequestResult_SUCCESS) {
              outputData = request->mOutput;
            }
          } else {
            result = SAKERequestResult_OUT_OF_MEMORY;
          }
        }
      }
    }
  }

  // call the callback
  if (request->mCallback) {
    request->mCallback(request->mSake, request, result, request->mInput,
                       outputData, request->mUserData);
  }

  // free data
  if (request->mInfo->mFreeDataFunc) {
    request->mInfo->mFreeDataFunc(request);
  }

  // free the output
  gsifree(request->mOutput);
  request->mOutput = NULL;

  // free the request
  sakeiFreeRequest(request);
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
SAKEStartRequestResult SAKE_CALL sakeiSetupRequest(SAKERequest request) {
  SAKEStartRequestResult result;
  SAKEIRequestInfo* info = request->mInfo;

  // validate the input
  result = info->mValidateInputFunc(request);
  if (result != SAKEStartRequestResult_SUCCESS)
    return result;

  // create the soap request
  request->mSoapRequest = gsXmlCreateStreamWriter(
      GSI_SAKE_SERVICE_NAMESPACES, GSI_SAKE_SERVICE_NAMESPACE_COUNT);
  if (!request->mSoapRequest)
    return SAKEStartRequestResult_OUT_OF_MEMORY;

  // open the request tag
  gsXmlWriteOpenTag(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                    request->mInfo->mFuncName);

  // write the common parameters
  gsXmlWriteIntElement(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                       "gameid", (gsi_u32)request->mSake->mGameId);
  gsXmlWriteStringElement(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                          "secretKey", request->mSake->mSecretKey);
  gsXmlWriteStringElement(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                          "loginTicket", request->mSake->mLoginTicket);

  // fill in the request-specific data
  result = info->mFillSoapRequestFunc(request);
  if (result != SAKEStartRequestResult_SUCCESS) {
    gsXmlFreeWriter(request->mSoapRequest);
    request->mSoapRequest = NULL;
    if (info->mFreeDataFunc)
      info->mFreeDataFunc(request);
    return result;
  }

  // close the request tag
  gsXmlWriteCloseTag(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                     request->mInfo->mFuncName);

  // close the stream writer
  gsXmlCloseWriter(request->mSoapRequest);

  return SAKEStartRequestResult_SUCCESS;
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
SAKEStartRequestResult SAKE_CALL sakeiStartRequest(SAKERequest request,
                                                   SAKEIRequestInfo* info) {
  SAKEStartRequestResult result;

  GS_ASSERT(request);
  GS_ASSERT(info);

  // store the info
  request->mInfo = info;

  // setup the request
  result = sakeiSetupRequest(request);
  if (result != SAKEStartRequestResult_SUCCESS)
    return result;

  // build the url if it hasn't been set
  if (sakeiSoapUrl[0] == '\0') {
    snprintf(sakeiSoapUrl, SAKE_MAX_URL_LENGTH,
             "http://%s.sake." GSI_DOMAIN_NAME
             "/SakeStorageServer/StorageServer.asmx",
             request->mSake->mGameName);
  }

  // execute the soap call (gsiExecuteSoap is kept as gsiExecuteSoap_800F4234 for MKW)
  gsiExecuteSoap_800F4234(sakeiSoapUrl, request->mInfo->mSoapAction, request->mSoapRequest,
              sakeiSoapCallback, request);

  return SAKEStartRequestResult_SUCCESS;
}
