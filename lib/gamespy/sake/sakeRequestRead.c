///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
#include "sakeRequest.h"
#include "sakeRequestInternal.h"

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
static inline SAKEStartRequestResult SAKE_CALL
sakeiValidateRequestFieldNames(char** fields, int numFields) {
  int i;

  for (i = 0; i < numFields; i++) {
    if (!fields[i] || !fields[i][0])
      return SAKEStartRequestResult_BAD_FIELD_NAME;
  }

  return SAKEStartRequestResult_SUCCESS;
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
static inline void SAKE_CALL sakeiFillSoapRequestFieldNames(SAKERequest request,
                                                            char** names,
                                                            int numNames) {
  int i;

  gsXmlWriteOpenTag(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                    "fields");

  for (i = 0; i < numNames; i++) {
    gsXmlWriteStringElement(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                            "string", names[i]);
  }

  gsXmlWriteCloseTag(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                     "fields");
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
static inline void SAKE_CALL sakeiFillSoapRequestRecordIds(SAKERequest request,
                                                           int* recordIds,
                                                           int numRecordIds) {
  int i;

  gsXmlWriteOpenTag(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                    "recordids");

  for (i = 0; i < numRecordIds; i++) {
    gsXmlWriteIntElement(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                         "int", (gsi_u32)recordIds[i]);
  }

  gsXmlWriteCloseTag(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                     "recordids");
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
static inline void SAKE_CALL sakeiFillSoapRequestOwnerIds(SAKERequest request,
                                                          int* ownerIds,
                                                          int numOwnerIds) {
  int i;

  gsXmlWriteOpenTag(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                    "ownerids");

  for (i = 0; i < numOwnerIds; i++) {
    gsXmlWriteIntElement(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                         "int", (gsi_u32)ownerIds[i]);
  }

  gsXmlWriteCloseTag(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                     "ownerids");
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
SAKERequestResult SAKE_CALL sakeiReadOutputRecords(SAKERequest request,
                                                   SAKEField*** outputRecordsPtr,
                                                   int* numRecordsPtr,
                                                   int numFields,
                                                   char** fieldNames) {
  SAKEField** records;
  SAKEField* record;
  SAKEField* field;
  int recordIndex;
  int fieldIndex;
  int numRecords;
  size_t size;

  // get to the start of the values
  if (gsi_is_false(gsXmlMoveToChild(request->mSoapResponse, "values")))
    return SAKERequestResult_MALFORMED_RESPONSE;

  // count the number of records
  numRecords =
      gsXmlCountChildren(request->mSoapResponse, "ArrayOfRecordValue");
  *numRecordsPtr = numRecords;

  // check for no records
  if (numRecords == 0) {
    *outputRecordsPtr = NULL;
    return SAKERequestResult_SUCCESS;
  }

  // allocate the array of records
  size = (sizeof(SAKEField*) * numRecords);
  records = (SAKEField**)gsimalloc(size);
  if (!records)
    return SAKERequestResult_OUT_OF_MEMORY;
  memset(records, 0, size);
  *outputRecordsPtr = records;

  // loop through the records
  for (recordIndex = 0; recordIndex < *numRecordsPtr; recordIndex++) {
    // move to this record
    if (gsi_is_false(
            gsXmlMoveToNext(request->mSoapResponse, "ArrayOfRecordValue")))
      return SAKERequestResult_MALFORMED_RESPONSE;

    // allocate the array of fields for this record
    size = (sizeof(SAKEField) * numFields);
    record = (SAKEField*)gsimalloc(size);
    if (!record)
      return SAKERequestResult_OUT_OF_MEMORY;
    memset(record, 0, size);
    records[recordIndex] = record;

    // check that the record has the right number of fields
    if (gsXmlCountChildren(request->mSoapResponse, "RecordValue") != numFields)
      return SAKERequestResult_MALFORMED_RESPONSE;

    // loop through the fields
    for (fieldIndex = 0; fieldIndex < numFields; fieldIndex++) {
      // setup the field pointer
      field = &record[fieldIndex];

      // set the field's name
      field->mName = fieldNames[fieldIndex];

      // move to this field
      if (gsi_is_false(gsXmlMoveToNext(request->mSoapResponse, "RecordValue")))
        return SAKERequestResult_MALFORMED_RESPONSE;

      // set the field's type and value based on the child element
      if (gsi_is_true(gsXmlMoveToChild(request->mSoapResponse, "byteValue"))) {
        int val;
        if (gsi_is_false(
                gsXmlReadChildAsInt(request->mSoapResponse, "value", &val)))
          return SAKERequestResult_MALFORMED_RESPONSE;
        field->mType = SAKEFieldType_BYTE;
        field->mValue.mByte = (gsi_u8)val;
      } else if (gsi_is_true(
                     gsXmlMoveToChild(request->mSoapResponse, "shortValue"))) {
        int val;
        if (gsi_is_false(
                gsXmlReadChildAsInt(request->mSoapResponse, "value", &val)))
          return SAKERequestResult_MALFORMED_RESPONSE;
        field->mType = SAKEFieldType_SHORT;
        field->mValue.mShort = (gsi_i16)val;
      } else if (gsi_is_true(
                     gsXmlMoveToChild(request->mSoapResponse, "intValue"))) {
        int val;
        if (gsi_is_false(
                gsXmlReadChildAsInt(request->mSoapResponse, "value", &val)))
          return SAKERequestResult_MALFORMED_RESPONSE;
        field->mType = SAKEFieldType_INT;
        field->mValue.mInt = (gsi_i32)val;
      } else if (gsi_is_true(
                     gsXmlMoveToChild(request->mSoapResponse, "floatValue"))) {
        float val;
        if (gsi_is_false(
                gsXmlReadChildAsFloat(request->mSoapResponse, "value", &val)))
          return SAKERequestResult_MALFORMED_RESPONSE;
        field->mType = SAKEFieldType_FLOAT;
        field->mValue.mFloat = val;
      } else if (gsi_is_true(gsXmlMoveToChild(request->mSoapResponse,
                                              "asciiStringValue"))) {
        char* str;
        int len;
        if (gsi_is_false(gsXmlReadChildAsString(request->mSoapResponse, "value",
                                                (const char**)&str, &len)))
          return SAKERequestResult_MALFORMED_RESPONSE;
        if (str)
          str[len] = '\0';
        else
          str = "";
        field->mType = SAKEFieldType_ASCII_STRING;
        field->mValue.mAsciiString = str;
      } else if (gsi_is_true(gsXmlMoveToChild(request->mSoapResponse,
                                              "unicodeStringValue"))) {
        char* str;
        int len;
        gsi_u16* ucs2;
        if (gsi_is_false(gsXmlReadChildAsString(request->mSoapResponse, "value",
                                                (const char**)&str, &len)))
          return SAKERequestResult_MALFORMED_RESPONSE;
        if (str)
          str[len] = '\0';
        else
          str = "";
        ucs2 = UTF8ToUCS2StringAlloc(str);
        if (!ucs2)
          return SAKERequestResult_OUT_OF_MEMORY;
        field->mType = SAKEFieldType_UNICODE_STRING;
        field->mValue.mUnicodeString = ucs2;
      } else if (gsi_is_true(gsXmlMoveToChild(request->mSoapResponse,
                                              "booleanValue"))) {
        char* str;
        int len;
        gsi_bool val;
        if (gsi_is_false(gsXmlReadChildAsString(request->mSoapResponse, "value",
                                                (const char**)&str, &len)))
          return SAKERequestResult_MALFORMED_RESPONSE;
        if (str) {
          str[len] = '\0';
          val = (strcmp(str, "true") == 0) ? gsi_true : gsi_false;
        } else {
          val = gsi_false;
        }
        field->mType = SAKEFieldType_BOOLEAN;
        field->mValue.mBoolean = val;
      } else if (gsi_is_true(gsXmlMoveToChild(request->mSoapResponse,
                                              "dateAndTimeValue"))) {
        time_t val;
        if (gsi_is_false(gsXmlReadChildAsDateTimeElement(
                request->mSoapResponse, "value", &val)))
          return SAKERequestResult_MALFORMED_RESPONSE;
        field->mType = SAKEFieldType_DATE_AND_TIME;
        field->mValue.mDateAndTime = val;
      } else if (gsi_is_true(gsXmlMoveToChild(request->mSoapResponse,
                                              "binaryDataValue"))) {
        gsi_u8* data;
        int len;
        if (gsi_is_false(gsXmlReadChildAsBase64Binary(request->mSoapResponse,
                                                      "value", NULL, &len)))
          return SAKERequestResult_MALFORMED_RESPONSE;
        if (len > 0) {
          data = (gsi_u8*)gsimalloc((size_t)len);
          if (!data)
            return SAKERequestResult_OUT_OF_MEMORY;
          if (gsi_is_false(gsXmlReadChildAsBase64Binary(request->mSoapResponse,
                                                        "value", data, &len))) {
            gsifree(data);
            return SAKERequestResult_MALFORMED_RESPONSE;
          }
        } else {
          data = NULL;
          len = 0;
        }
        field->mType = SAKEFieldType_BINARY_DATA;
        field->mValue.mBinaryData.mLength = len;
        field->mValue.mBinaryData.mValue = data;
      } else {
        return SAKERequestResult_UNKNOWN_ERROR;
      }
    }
  }

  return SAKERequestResult_SUCCESS;
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void SAKE_CALL sakeiFreeOutputRecords(int numFields, int numRecords,
                                      SAKEField** records) {
  int i, j;

  if (records == NULL)
    return;

  for (i = 0; i < numRecords; i++) {
    for (j = 0; j < numFields; j++) {
      if (records[i][j].mType == SAKEFieldType_BINARY_DATA &&
          records[i][j].mValue.mBinaryData.mValue != NULL) {
        gsifree(records[i][j].mValue.mBinaryData.mValue);
      }
      if (records[i][j].mType == SAKEFieldType_UNICODE_STRING) {
        gsifree(records[i][j].mValue.mUnicodeString);
      }
    }
    gsifree(records[i]);
  }
  gsifree(records);
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
// Search For Records

SAKEStartRequestResult SAKE_CALL
sakeiSearchForRecordsValidateInput(SAKERequest request) {
  SAKESearchForRecordsInput* input =
      (SAKESearchForRecordsInput*)request->mInput;

  // check the tableid
  if (!input->mTableId)
    return SAKEStartRequestResult_BAD_TABLEID;

  // check the num fields
  if (input->mNumFields <= 0)
    return SAKEStartRequestResult_BAD_NUM_FIELDS;

  // check for NULL field names
  if (!input->mFieldNames)
    return SAKEStartRequestResult_BAD_FIELDS;

  // check the offset
  if (input->mOffset < 0)
    return SAKEStartRequestResult_BAD_OFFSET;

  // check the max
  if (input->mMaxRecords <= 0)
    return SAKEStartRequestResult_BAD_MAX;

  // check the field names
  return sakeiValidateRequestFieldNames(input->mFieldNames, input->mNumFields);
}

SAKEStartRequestResult SAKE_CALL
sakeiSearchForRecordsFillSoapRequest(SAKERequest request) {
  SAKESearchForRecordsInput* input =
      (SAKESearchForRecordsInput*)request->mInput;

  // write the table id
  gsXmlWriteStringElement(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                          "tableid", input->mTableId);

  // write the filter
  if (input->mFilter)
    gsXmlWriteTStringElement(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                             "filter", input->mFilter);

  // write the sort
  if (input->mSort)
    gsXmlWriteStringElement(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                            "sort", input->mSort);

  // write the offset
  gsXmlWriteIntElement(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                       "offset", (gsi_u32)input->mOffset);

  // write the max
  gsXmlWriteIntElement(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE, "max",
                       (gsi_u32)input->mMaxRecords);

  // write the target record filter
  if (input->mTargetRecordFilter)
    gsXmlWriteTStringElement(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                             "targetfilter", input->mTargetRecordFilter);

  // write the surrounding records count
  gsXmlWriteIntElement(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                       "surrounding", (gsi_u32)input->mSurroundingRecordsCount);

  // write the ownerids
  sakeiFillSoapRequestOwnerIds(request, input->mOwnerIds, input->mNumOwnerIds);

  // write the cache flag
  gsXmlWriteIntElement(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                       "cacheFlag", (gsi_u32)input->mCacheFlag);

  // write the field names
  sakeiFillSoapRequestFieldNames(request, input->mFieldNames,
                                 input->mNumFields);

  return SAKEStartRequestResult_SUCCESS;
}

SAKERequestResult SAKE_CALL
sakeiSearchForRecordsProcessSoapResponse(SAKERequest request) {
  SAKESearchForRecordsInput* input =
      (SAKESearchForRecordsInput*)request->mInput;
  SAKESearchForRecordsOutput* output =
      (SAKESearchForRecordsOutput*)request->mOutput;

  // read the records
  return sakeiReadOutputRecords(request, &output->mRecords,
                                &output->mNumRecords, input->mNumFields,
                                input->mFieldNames);
}

void SAKE_CALL sakeiSearchForRecordsFreeData(SAKERequest request) {
  SAKESearchForRecordsInput* input =
      (SAKESearchForRecordsInput*)request->mInput;
  SAKESearchForRecordsOutput* output =
      (SAKESearchForRecordsOutput*)request->mOutput;

  if (output == NULL)
    return;

  sakeiFreeOutputRecords(input->mNumFields, output->mNumRecords,
                         output->mRecords);
}

SAKEStartRequestResult SAKE_CALL
sakeiStartSearchForRecordsRequest(SAKERequest request) {
  static SAKEIRequestInfo info = {
      sizeof(SAKESearchForRecordsOutput),
      SAKEI_FUNC_NAME_STRINGS("SearchForRecords"),
      sakeiSearchForRecordsValidateInput,
      sakeiSearchForRecordsFillSoapRequest,
      sakeiSearchForRecordsProcessSoapResponse,
      sakeiSearchForRecordsFreeData};

  return sakeiStartRequest(request, &info);
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
// Get My Records

SAKEStartRequestResult SAKE_CALL
sakeiGetMyRecordsValidateInput(SAKERequest request) {
  SAKEGetMyRecordsInput* input = (SAKEGetMyRecordsInput*)request->mInput;

  // check the tableid
  if (!input->mTableId)
    return SAKEStartRequestResult_BAD_TABLEID;

  // check the num fields
  if (input->mNumFields <= 0)
    return SAKEStartRequestResult_BAD_NUM_FIELDS;

  // check for NULL field names
  if (!input->mFieldNames)
    return SAKEStartRequestResult_BAD_FIELDS;

  // check the field names
  return sakeiValidateRequestFieldNames(input->mFieldNames, input->mNumFields);
}

SAKEStartRequestResult SAKE_CALL
sakeiGetMyRecordsFillSoapRequest(SAKERequest request) {
  SAKEGetMyRecordsInput* input = (SAKEGetMyRecordsInput*)request->mInput;

  // write the table id
  gsXmlWriteStringElement(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                          "tableid", input->mTableId);

  // write the field names
  sakeiFillSoapRequestFieldNames(request, input->mFieldNames,
                                 input->mNumFields);

  return SAKEStartRequestResult_SUCCESS;
}

SAKERequestResult SAKE_CALL
sakeiGetMyRecordsProcessSoapResponse(SAKERequest request) {
  SAKEGetMyRecordsInput* input = (SAKEGetMyRecordsInput*)request->mInput;
  SAKEGetMyRecordsOutput* output = (SAKEGetMyRecordsOutput*)request->mOutput;

  // read the records
  return sakeiReadOutputRecords(request, &output->mRecords,
                                &output->mNumRecords, input->mNumFields,
                                input->mFieldNames);
}

void SAKE_CALL sakeiGetMyRecordsFreeData(SAKERequest request) {
  SAKEGetMyRecordsInput* input = (SAKEGetMyRecordsInput*)request->mInput;
  SAKEGetMyRecordsOutput* output = (SAKEGetMyRecordsOutput*)request->mOutput;

  if (output == NULL)
    return;

  sakeiFreeOutputRecords(input->mNumFields, output->mNumRecords,
                         output->mRecords);
}

SAKEStartRequestResult SAKE_CALL
sakeiStartGetMyRecordsRequest(SAKERequest request) {
  static SAKEIRequestInfo info = {
      sizeof(SAKEGetMyRecordsOutput),
      SAKEI_FUNC_NAME_STRINGS("GetMyRecords"),
      sakeiGetMyRecordsValidateInput,
      sakeiGetMyRecordsFillSoapRequest,
      sakeiGetMyRecordsProcessSoapResponse,
      sakeiGetMyRecordsFreeData};

  return sakeiStartRequest(request, &info);
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
// Get Specific Records

SAKEStartRequestResult SAKE_CALL
sakeiGetSpecificRecordsValidateInput(SAKERequest request) {
  SAKEGetSpecificRecordsInput* input =
      (SAKEGetSpecificRecordsInput*)request->mInput;

  // check the tableid
  if (!input->mTableId)
    return SAKEStartRequestResult_BAD_TABLEID;

  // check the num recordids
  if (input->mNumRecordIds <= 0)
    return SAKEStartRequestResult_BAD_NUM_RECORDIDS;

  // check for NULL recordids
  if (!input->mRecordIds)
    return SAKEStartRequestResult_BAD_RECORDIDS;

  // check the num fields
  if (input->mNumFields <= 0)
    return SAKEStartRequestResult_BAD_NUM_FIELDS;

  // check for NULL field names
  if (!input->mFieldNames)
    return SAKEStartRequestResult_BAD_FIELDS;

  // check the field names
  return sakeiValidateRequestFieldNames(input->mFieldNames, input->mNumFields);
}

SAKEStartRequestResult SAKE_CALL
sakeiGetSpecificRecordsFillSoapRequest(SAKERequest request) {
  SAKEGetSpecificRecordsInput* input =
      (SAKEGetSpecificRecordsInput*)request->mInput;

  // write the table id
  gsXmlWriteStringElement(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                          "tableid", input->mTableId);

  // write the recordids
  sakeiFillSoapRequestRecordIds(request, input->mRecordIds,
                                input->mNumRecordIds);

  // write the field names
  sakeiFillSoapRequestFieldNames(request, input->mFieldNames,
                                 input->mNumFields);

  return SAKEStartRequestResult_SUCCESS;
}

SAKERequestResult SAKE_CALL
sakeiGetSpecificRecordsProcessSoapResponse(SAKERequest request) {
  SAKEGetSpecificRecordsInput* input =
      (SAKEGetSpecificRecordsInput*)request->mInput;
  SAKEGetSpecificRecordsOutput* output =
      (SAKEGetSpecificRecordsOutput*)request->mOutput;

  // read the records
  return sakeiReadOutputRecords(request, &output->mRecords,
                                &output->mNumRecords, input->mNumFields,
                                input->mFieldNames);
}

void SAKE_CALL sakeiGetSpecificRecordsFreeData(SAKERequest request) {
  SAKEGetSpecificRecordsInput* input =
      (SAKEGetSpecificRecordsInput*)request->mInput;
  SAKEGetSpecificRecordsOutput* output =
      (SAKEGetSpecificRecordsOutput*)request->mOutput;

  if (output == NULL)
    return;

  sakeiFreeOutputRecords(input->mNumFields, output->mNumRecords,
                         output->mRecords);
}

SAKEStartRequestResult SAKE_CALL
sakeiStartGetSpecificRecordsRequest(SAKERequest request) {
  static SAKEIRequestInfo info = {
      sizeof(SAKEGetSpecificRecordsOutput),
      SAKEI_FUNC_NAME_STRINGS("GetSpecificRecords"),
      sakeiGetSpecificRecordsValidateInput,
      sakeiGetSpecificRecordsFillSoapRequest,
      sakeiGetSpecificRecordsProcessSoapResponse,
      sakeiGetSpecificRecordsFreeData};

  return sakeiStartRequest(request, &info);
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
// Get Random Record

SAKEStartRequestResult SAKE_CALL
sakeiGetRandomRecordValidateInput(SAKERequest request) {
  SAKEGetRandomRecordInput* input =
      (SAKEGetRandomRecordInput*)request->mInput;

  // check the tableid
  if (!input->mTableId)
    return SAKEStartRequestResult_BAD_TABLEID;

  // check the num fields
  if (input->mNumFields <= 0)
    return SAKEStartRequestResult_BAD_NUM_FIELDS;

  // check for NULL field names
  if (!input->mFieldNames)
    return SAKEStartRequestResult_BAD_FIELDS;

  // check the field names
  return sakeiValidateRequestFieldNames(input->mFieldNames, input->mNumFields);
}

SAKEStartRequestResult SAKE_CALL
sakeiGetRandomRecordFillSoapRequest(SAKERequest request) {
  SAKEGetRandomRecordInput* input =
      (SAKEGetRandomRecordInput*)request->mInput;

  // write the table id
  gsXmlWriteStringElement(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                          "tableid", input->mTableId);

  // write the filter
  if (input->mFilter)
    gsXmlWriteTStringElement(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                             "filter", input->mFilter);

  // write the max (always 1)
  gsXmlWriteIntElement(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE, "max",
                       1);

  // write the field names
  sakeiFillSoapRequestFieldNames(request, input->mFieldNames,
                                 input->mNumFields);

  return SAKEStartRequestResult_SUCCESS;
}

SAKERequestResult SAKE_CALL
sakeiGetRandomRecordProcessSoapResponse(SAKERequest request) {
  SAKEGetRandomRecordInput* input =
      (SAKEGetRandomRecordInput*)request->mInput;
  SAKEGetRandomRecordOutput* output =
      (SAKEGetRandomRecordOutput*)request->mOutput;
  SAKEField** records;
  int numRecords;
  SAKERequestResult result;

  // read the records
  result = sakeiReadOutputRecords(request, &records, &numRecords,
                                  input->mNumFields, input->mFieldNames);
  if (result == SAKERequestResult_SUCCESS) {
    if (records != NULL && numRecords > 0)
      output->mRecord = records[0];
    else
      output->mRecord = NULL;
  }

  gsifree(records);

  return result;
}

static inline void SAKE_CALL sakeiFreeOutputRecord(int numFields,
                                                   SAKEField* record) {
  int i;

  if (record == NULL)
    return;

  for (i = 0; i < numFields; i++) {
    if (record[i].mType == SAKEFieldType_BINARY_DATA &&
        record[i].mValue.mBinaryData.mValue != NULL) {
      gsifree(record[i].mValue.mBinaryData.mValue);
    }
    if (record[i].mType == SAKEFieldType_UNICODE_STRING) {
      gsifree(record[i].mValue.mUnicodeString);
    }
  }
  gsifree(record);
}

void SAKE_CALL sakeiGetRandomRecordFreeData(SAKERequest request) {
  SAKEGetRandomRecordInput* input =
      (SAKEGetRandomRecordInput*)request->mInput;
  SAKEGetRandomRecordOutput* output =
      (SAKEGetRandomRecordOutput*)request->mOutput;

  if (output == NULL)
    return;

  sakeiFreeOutputRecord(input->mNumFields, output->mRecord);
}

SAKEStartRequestResult SAKE_CALL
sakeiStartGetRandomRecordRequest(SAKERequest request) {
  static SAKEIRequestInfo info = {
      sizeof(SAKEGetRandomRecordOutput),
      SAKEI_FUNC_NAME_STRINGS("GetRandomRecords"),
      sakeiGetRandomRecordValidateInput,
      sakeiGetRandomRecordFillSoapRequest,
      sakeiGetRandomRecordProcessSoapResponse,
      sakeiGetRandomRecordFreeData};

  return sakeiStartRequest(request, &info);
}
