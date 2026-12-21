/* GameSpy sake: request results and sending a request to the data base. */
#include "wwdiy/net_stack.h"

int gsifree();
int gsiExecuteSoap();
int gsXmlWriteStringElement();
int sakeiGetHeaderValueInt();
int sakeiStartRequest();
int sakeiFillSoapRequestFieldValues();
int OS_SNPrintf();
extern const char str_Sake_File_Result[];
extern const char str_Sake_File_Id[];
extern const char str_Success[];
extern const char str_SecretKeyInvalid[];
extern const char str_ServiceDisabled[];
extern const char str_DatabaseUnavailable[];
extern const char str_LoginTicketInvalid[];
extern const char str_LoginTicketExpired[];
extern const char str_TableNotFound[];
extern const char str_RecordNotFound[];
extern const char str_FieldNotFound[];
extern const char str_FieldTypeInvalid[];
extern const char str_NoPermission[];
extern const char str_RecordLimitReached[];
extern const char str_AlreadyRated[];
extern const char str_NotRateable[];
extern const char str_NotOwned[];
extern const char str_FilterInvalid[];
extern const char str_SortInvalid[];
extern const char str_TargetFilterInvalid[];
extern const char str_http_s_sake_gs_nintendowifi_net_SakeStorageServe[];
extern SakeRequestInfo gSakeCreateRecordInfo;
extern const char str_ns1_020c7470[];
extern const char str_tableid_020c7524[];
extern const char str_recordid_020c752c[];
extern int sakeiParseFileResult();
extern s8 gSakeServiceUrl[];
int gsXmlReadChildAsInt();
int strcmp();
void sakeiSoapCallback();

/* Reads the result of a file upload or download from the HTTP headers; 0
 * when they have none. */
int sakeGetFileResultFromHeaders(char *headers, int *result) {
    int value;

    if (sakeiGetHeaderValueInt(headers, str_Sake_File_Result, &value) == 0) {
        return 0;
    }
    *result = sakeiParseFileResult(value);
    return 1;
}

/* Frees the sake state (the argument is passed on). */
void sakeShutdown(void) {
    gsifree();
}

/* Turns the result of the HTTP transfer into a request result. */
int sakeiCheckHttpResult(int httpResult) {
    switch (httpResult) {
    case 0:
        return SAKE_RESULT_SUCCESS;
    case 1:
        return SAKE_RESULT_OUT_OF_MEMORY;
    default:
        return SAKE_RESULT_CONNECTION_ERROR;
    }
}

/* Frees a request (the argument is passed on). */
void sakeiFreeRequest(void) {
    gsifree();
}

/* Turns the server's answer into a request result. */
int sakeiCheckSakeResult(char *result) {
    if (strcmp(result, str_Success) == 0) {
        return SAKE_RESULT_SUCCESS;
    }
    if (strcmp(result, str_SecretKeyInvalid) == 0) {
        return SAKE_RESULT_SECRET_KEY_INVALID;
    }
    if (strcmp(result, str_ServiceDisabled) == 0) {
        return SAKE_RESULT_SERVICE_DISABLED;
    }
    if (strcmp(result, str_DatabaseUnavailable) == 0) {
        return SAKE_RESULT_DATABASE_UNAVAILABLE;
    }
    if (strcmp(result, str_LoginTicketInvalid) == 0) {
        return SAKE_RESULT_LOGIN_TICKET_INVALID;
    }
    if (strcmp(result, str_LoginTicketExpired) == 0) {
        return SAKE_RESULT_LOGIN_TICKET_EXPIRED;
    }
    if (strcmp(result, str_TableNotFound) == 0) {
        return SAKE_RESULT_TABLE_NOT_FOUND;
    }
    if (strcmp(result, str_RecordNotFound) == 0) {
        return SAKE_RESULT_RECORD_NOT_FOUND;
    }
    if (strcmp(result, str_FieldNotFound) == 0) {
        return SAKE_RESULT_FIELD_NOT_FOUND;
    }
    if (strcmp(result, str_FieldTypeInvalid) == 0) {
        return SAKE_RESULT_FIELD_TYPE_INVALID;
    }
    if (strcmp(result, str_NoPermission) == 0) {
        return SAKE_RESULT_NO_PERMISSION;
    }
    if (strcmp(result, str_RecordLimitReached) == 0) {
        return SAKE_RESULT_RECORD_LIMIT_REACHED;
    }
    if (strcmp(result, str_AlreadyRated) == 0) {
        return SAKE_RESULT_ALREADY_RATED;
    }
    if (strcmp(result, str_NotRateable) == 0) {
        return SAKE_RESULT_NOT_RATEABLE;
    }
    if (strcmp(result, str_NotOwned) == 0) {
        return SAKE_RESULT_NOT_OWNED;
    }
    if (strcmp(result, str_FilterInvalid) == 0) {
        return SAKE_RESULT_FILTER_INVALID;
    }
    if (strcmp(result, str_SortInvalid) == 0) {
        return SAKE_RESULT_SORT_INVALID;
    }
    if (strcmp(result, str_TargetFilterInvalid) == 0) {
        return SAKE_RESULT_TARGET_FILTER_INVALID;
    }
    return SAKE_RESULT_UNKNOWN_ERROR;
}

/* Reads the number the server gave to an uploaded file from the headers. */
void sakeGetFileIdFromHeaders(char *headers, int *fileId) {
    sakeiGetHeaderValueInt(headers, str_Sake_File_Id, fileId);
}

/* Posts the request to the storage server of the game; the callback of this
 * file's neighbour reads the answer. */
void sakeiExecuteRequest(SakeRequest *request) {
    if (gSakeServiceUrl[0] == 0) {
        OS_SNPrintf(gSakeServiceUrl, SAKE_MAX_URL_SIZE, str_http_s_sake_gs_nintendowifi_net_SakeStorageServe,
                    request->sake->gameName);
    }
    gsiExecuteSoap(gSakeServiceUrl, request->info->soapAction, request->soapRequest, sakeiSoapCallback, request);
}

/* CreateRecord: writes the table and the fields into the request. */
int sakeiCreateRecordFillSoapRequest(SakeRequest *request) {
    SakeCreateRecordInput *input;

    input = (SakeCreateRecordInput *)request->input;
    gsXmlWriteStringElement(request->soapRequest, str_ns1_020c7470, str_tableid_020c7524, input->tableId);
    sakeiFillSoapRequestFieldValues(request, input->fields, input->fieldCount);
    return SAKE_START_SUCCESS;
}

/* CreateRecord: reads the number of the new record from the answer. */
int sakeiCreateRecordProcessSoapResponse(SakeRequest *request) {
    if (gsXmlReadChildAsInt(request->soapResponse, str_recordid_020c752c, request->output) == 0) {
        return SAKE_RESULT_MALFORMED_RESPONSE;
    }
    return SAKE_RESULT_SUCCESS;
}

void sakeiStartCreateRecordRequest(SakeRequest *request) {
    sakeiStartRequest(request, &gSakeCreateRecordInfo);
}
