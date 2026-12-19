/* GameSpy sake: request results and sending a request to the data base. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define sakeGetFileResultFromHeaders main_0207682c_usa_m2c
#define sakeShutdown main_02076534_usa_m2c
#define sakeiCheckHttpResult main_02076928_usa_m2c
#define sakeiFreeRequest main_0207691c_usa_m2c
#define sakeiCheckSakeResult main_02076954_usa_m2c
#define sakeGetFileIdFromHeaders main_02076870_usa_m2c
#define sakeiExecuteRequest main_02076d98_usa_m2c
#define sakeiCreateRecordFillSoapRequest main_02077284_usa_m2c
#define sakeiCreateRecordProcessSoapResponse main_020772c0_usa_m2c
#define sakeiStartCreateRecordRequest main_020772ec_usa_m2c
#define strcmp target_020ab570
#define gSakeServiceUrl target_021cd8c4
#define gsifree target_0205122c
#define sakeiGetHeaderValueInt target_020767e4
#define gsiExecuteSoap target_02053858
#define gsXmlWriteStringElement target_02055f18
#define sakeiStartRequest target_02076df8
#define sakeiFillSoapRequestFieldValues target_02076ed8
#define OS_SNPrintf target_02092cfc
#define str_Sake_File_Result target_020c70d8
#define str_Sake_File_Id target_020c70ec
#define str_Success target_020c7120
#define str_SecretKeyInvalid target_020c7128
#define str_ServiceDisabled target_020c713c
#define str_DatabaseUnavailable target_020c714c
#define str_LoginTicketInvalid target_020c7160
#define str_LoginTicketExpired target_020c7174
#define str_TableNotFound target_020c7188
#define str_RecordNotFound target_020c7198
#define str_FieldNotFound target_020c71a8
#define str_FieldTypeInvalid target_020c71b8
#define str_NoPermission target_020c71cc
#define str_RecordLimitReached target_020c71dc
#define str_AlreadyRated target_020c71f0
#define str_NotRateable target_020c7200
#define str_NotOwned target_020c720c
#define str_FilterInvalid target_020c7218
#define str_SortInvalid target_020c7228
#define str_TargetFilterInvalid target_020c7234
#define str_http_s_sake_gs_nintendowifi_net_SakeStorageServe target_020c726c
#define gSakeCreateRecordInfo target_020c738c
#define str_ns1_020c7470 target_020c7470
#define str_tableid_020c7524 target_020c7524
#define str_recordid_020c752c target_020c752c
#define sakeiParseFileResult target_020767d8
#define gsXmlReadChildAsInt target_02056984
#define sakeiSoapCallback target_02076b54
/* NAMES END */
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
