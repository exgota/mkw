///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
#include "sakeRequest.h"
#include "sakeRequestInternal.h"

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
SAKEStartRequestResult SAKE_CALL sakeiValidateRequestFields(SAKEField* fields,
                                                            int numFields) {
  int i;

  for (i = 0; i < numFields; i++) {
    if (!fields[i].mName || !fields[i].mName[0])
      return SAKEStartRequestResult_BAD_FIELD_NAME;
    if ((fields[i].mType < 0) ||
        (fields[i].mType >= SAKEFieldType_NUM_FIELD_TYPES))
      return SAKEStartRequestResult_BAD_FIELD_TYPE;
    if (fields[i].mType == SAKEFieldType_ASCII_STRING) {
      if (!fields[i].mValue.mAsciiString)
        return SAKEStartRequestResult_BAD_FIELD_VALUE;
    }
    if (fields[i].mType == SAKEFieldType_UNICODE_STRING) {
      if (!fields[i].mValue.mUnicodeString)
        return SAKEStartRequestResult_BAD_FIELD_VALUE;
    }
    if (fields[i].mType == SAKEFieldType_BINARY_DATA) {
      if (fields[i].mValue.mBinaryData.mLength < 0)
        return SAKEStartRequestResult_BAD_FIELD_VALUE;
      if (!fields[i].mValue.mBinaryData.mValue &&
          (fields[i].mValue.mBinaryData.mLength > 0))
        return SAKEStartRequestResult_BAD_FIELD_VALUE;
    }
  }

  return SAKEStartRequestResult_SUCCESS;
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void SAKE_CALL sakeiFillSoapRequestFieldValues(SAKERequest request,
                                               SAKEField* fields,
                                               int numFields) {
  SAKEField* field;
  int i;

  gsXmlWriteOpenTag(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                    "values");

  for (i = 0; i < numFields; i++) {
    field = &fields[i];

    gsXmlWriteOpenTag(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                      "RecordField");
    gsXmlWriteStringElement(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                            "name", field->mName);
    gsXmlWriteOpenTag(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                      "value");

    if (field->mType == SAKEFieldType_BYTE) {
      gsXmlWriteOpenTag(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                        "byteValue");
      gsXmlWriteIntElement(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                           "value", field->mValue.mByte);
      gsXmlWriteCloseTag(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                         "byteValue");
    } else if (field->mType == SAKEFieldType_SHORT) {
      gsXmlWriteOpenTag(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                        "shortValue");
      gsXmlWriteIntElement(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                           "value", field->mValue.mShort);
      gsXmlWriteCloseTag(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                         "shortValue");
    } else if (field->mType == SAKEFieldType_INT) {
      gsXmlWriteOpenTag(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                        "intValue");
      gsXmlWriteIntElement(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                           "value", field->mValue.mInt);
      gsXmlWriteCloseTag(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                         "intValue");
    } else if (field->mType == SAKEFieldType_FLOAT) {
      gsXmlWriteOpenTag(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                        "floatValue");
      gsXmlWriteFloatElement(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                             "value", field->mValue.mFloat);
      gsXmlWriteCloseTag(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                         "floatValue");
    } else if (field->mType == SAKEFieldType_ASCII_STRING) {
      gsXmlWriteOpenTag(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                        "asciiStringValue");
      gsXmlWriteStringElement(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                              "value", field->mValue.mAsciiString);
      gsXmlWriteCloseTag(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                         "asciiStringValue");
    } else if (field->mType == SAKEFieldType_UNICODE_STRING) {
      gsXmlWriteOpenTag(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                        "unicodeStringValue");
      gsXmlWriteUnicodeStringElement(request->mSoapRequest,
                                     GSI_SAKE_SERVICE_NAMESPACE, "value",
                                     field->mValue.mUnicodeString);
      gsXmlWriteCloseTag(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                         "unicodeStringValue");
    } else if (field->mType == SAKEFieldType_BOOLEAN) {
      gsXmlWriteOpenTag(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                        "booleanValue");
      gsXmlWriteIntElement(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                           "value",
                           (gsi_u32)(field->mValue.mBoolean != gsi_false));
      gsXmlWriteCloseTag(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                         "booleanValue");
    } else if (field->mType == SAKEFieldType_DATE_AND_TIME) {
      gsXmlWriteOpenTag(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                        "dateAndTimeValue");
      gsXmlWriteDateTimeElement(request->mSoapRequest,
                                GSI_SAKE_SERVICE_NAMESPACE, "value",
                                field->mValue.mDateAndTime);
      gsXmlWriteCloseTag(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                         "dateAndTimeValue");
    } else if (field->mType == SAKEFieldType_BINARY_DATA) {
      gsXmlWriteOpenTag(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                        "binaryDataValue");
      gsXmlWriteBase64BinaryElement(request->mSoapRequest,
                                    GSI_SAKE_SERVICE_NAMESPACE, "value",
                                    field->mValue.mBinaryData.mValue,
                                    field->mValue.mBinaryData.mLength);
      gsXmlWriteCloseTag(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                         "binaryDataValue");
    } else {
      GS_FAIL();
    }

    gsXmlWriteCloseTag(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                       "value");
    gsXmlWriteCloseTag(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                       "RecordField");
  }

  gsXmlWriteCloseTag(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                     "values");
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
// Create Record

SAKEStartRequestResult SAKE_CALL
sakeiCreateRecordValidateInput(SAKERequest request) {
  SAKECreateRecordInput* input = (SAKECreateRecordInput*)request->mInput;

  // check the tableid
  if (!input->mTableId)
    return SAKEStartRequestResult_BAD_TABLEID;

  // check the num fields
  if (input->mNumFields < 0)
    return SAKEStartRequestResult_BAD_NUM_FIELDS;

  // check for NULL fields
  if (!input->mFields && (input->mNumFields > 0))
    return SAKEStartRequestResult_BAD_FIELDS;

  // check the fields
  return sakeiValidateRequestFields(input->mFields, input->mNumFields);
}

SAKEStartRequestResult SAKE_CALL
sakeiCreateRecordFillSoapRequest(SAKERequest request) {
  SAKECreateRecordInput* input = (SAKECreateRecordInput*)request->mInput;

  // write the table id
  gsXmlWriteStringElement(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                          "tableid", input->mTableId);

  // fill in the field values
  sakeiFillSoapRequestFieldValues(request, input->mFields, input->mNumFields);

  return SAKEStartRequestResult_SUCCESS;
}

SAKERequestResult SAKE_CALL
sakeiCreateRecordProcessSoapResponse(SAKERequest request) {
  SAKECreateRecordOutput* output = (SAKECreateRecordOutput*)request->mOutput;

  // fill in the recordid
  if (gsi_is_false(gsXmlReadChildAsInt(request->mSoapResponse, "recordid",
                                       &output->mRecordId))) {
    return SAKERequestResult_MALFORMED_RESPONSE;
  }

  return SAKERequestResult_SUCCESS;
}

SAKEStartRequestResult SAKE_CALL
sakeiStartCreateRecordRequest(SAKERequest request) {
  static SAKEIRequestInfo info = {
      sizeof(SAKECreateRecordOutput),
      SAKEI_FUNC_NAME_STRINGS("CreateRecord"),
      sakeiCreateRecordValidateInput,
      sakeiCreateRecordFillSoapRequest,
      sakeiCreateRecordProcessSoapResponse,
      NULL};

  return sakeiStartRequest(request, &info);
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
// Update Record

SAKEStartRequestResult SAKE_CALL
sakeiUpdateRecordValidateInput(SAKERequest request) {
  SAKEUpdateRecordInput* input = (SAKEUpdateRecordInput*)request->mInput;

  // check the tableid
  if (!input->mTableId)
    return SAKEStartRequestResult_BAD_TABLEID;

  // check the num fields
  if (input->mNumFields <= 0)
    return SAKEStartRequestResult_BAD_NUM_FIELDS;

  // check for NULL fields
  if (!input->mFields)
    return SAKEStartRequestResult_BAD_FIELDS;

  // check the fields
  return sakeiValidateRequestFields(input->mFields, input->mNumFields);
}

SAKEStartRequestResult SAKE_CALL
sakeiUpdateRecordFillSoapRequest(SAKERequest request) {
  SAKEUpdateRecordInput* input = (SAKEUpdateRecordInput*)request->mInput;

  // write the table id
  gsXmlWriteStringElement(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                          "tableid", input->mTableId);

  // write the recordid
  gsXmlWriteIntElement(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                       "recordid", (gsi_u32)input->mRecordId);

  // fill in the field values
  sakeiFillSoapRequestFieldValues(request, input->mFields, input->mNumFields);

  return SAKEStartRequestResult_SUCCESS;
}

SAKEStartRequestResult SAKE_CALL
sakeiStartUpdateRecordRequest(SAKERequest request) {
  static SAKEIRequestInfo info = {
      0,
      SAKEI_FUNC_NAME_STRINGS("UpdateRecord"),
      sakeiUpdateRecordValidateInput,
      sakeiUpdateRecordFillSoapRequest,
      NULL,
      NULL};

  return sakeiStartRequest(request, &info);
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
// Delete Record

SAKEStartRequestResult SAKE_CALL
sakeiDeleteRecordValidateInput(SAKERequest request) {
  SAKEDeleteRecordInput* input = (SAKEDeleteRecordInput*)request->mInput;

  // check the tableid
  if (!input->mTableId)
    return SAKEStartRequestResult_BAD_TABLEID;

  return SAKEStartRequestResult_SUCCESS;
}

SAKEStartRequestResult SAKE_CALL
sakeiDeleteRecordFillSoapRequest(SAKERequest request) {
  SAKEDeleteRecordInput* input = (SAKEDeleteRecordInput*)request->mInput;

  // write the table id
  gsXmlWriteStringElement(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                          "tableid", input->mTableId);

  // write the recordid
  gsXmlWriteIntElement(request->mSoapRequest, GSI_SAKE_SERVICE_NAMESPACE,
                       "recordid", (gsi_u32)input->mRecordId);

  return SAKEStartRequestResult_SUCCESS;
}

SAKEStartRequestResult SAKE_CALL
sakeiStartDeleteRecordRequest(SAKERequest request) {
  static SAKEIRequestInfo info = {
      0,
      SAKEI_FUNC_NAME_STRINGS("DeleteRecord"),
      sakeiDeleteRecordValidateInput,
      sakeiDeleteRecordFillSoapRequest,
      NULL,
      NULL};

  return sakeiStartRequest(request, &info);
}
