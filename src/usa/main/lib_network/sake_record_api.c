/* GameSpy serverbrowsing: the list of servers; sake: starting requests and
 * checking their input. */
#include "wwdiy/net_stack.h"

/* The build resolves calls by address, so a call to a function of this very
 * file goes through these names. */
#define CallSBSetLastListErrorPtr target_02075550

extern int ArrayFree();
extern int ArrayLength();
extern void *ArrayNth();
extern int ArrayDeleteAt();
extern int ServerBrowserHalt();
extern int AddServerToDeadlist();
extern int SBServerListClear();
extern int SBReleaseStr();
extern int SBServerListDisconnect();
extern int CallSBSetLastListErrorPtr();
extern int sakeiRunRequest();
extern int sakeiSetupRequest();
extern int sakeiExecuteRequest();
extern int sakeiValidateRequestFields();
extern int sakeiValidateRequestFieldNames();
extern int memcpy();
extern unsigned int strlen();
extern int strncmp();
extern char *gQueryErrorPrefix;
extern SBServer *gSBNullServer;
extern void sakeiStartCreateRecordRequest();
extern void sakeiStartUpdateRecordRequest();
extern void sakeiStartDeleteRecordRequest();
extern void sakeiStartSearchForRecordsRequest();
extern void sakeiStartGetMyRecordsRequest();
extern void sakeiStartGetSpecificRecordsRequest();

/* Stops the browser and forgets the servers found. */
int ServerBrowserClear(SBServerBrowser *browser)
{
  ServerBrowserHalt(browser);
  return SBServerListClear(&browser->list);
}

/* Our own address as the master server sees it. */
u32 ServerBrowserGetMyPublicIPAddr(SBServerBrowser *browser)
{
    return browser->list.myPublicIp;
}

/* Takes a server out of the list. It is only freed later, as the callback
 * may still hold it. */
int SBServerListRemoveAt(SBServerList *list, int index)
{
  SBServer **entry;
  SBServer *server;

  entry = (SBServer **)ArrayNth(list->servers, index);
  server = *entry;
  list->callback(list, SB_LIST_SERVER_DELETED, *entry, list->instance);
  ArrayDeleteAt(list->servers, index);
  return AddServerToDeadlist(list, server);
}

SBServer *SBServerListNth(SBServerList *list, int index)
{
  return *(SBServer **)ArrayNth(list->servers, index);
}

/* The master server hung up. If what it sent last begins with
 * "Query Error: ", the rest is the reason: it is kept, and the callback
 * hears of the error before the disconnect. */
int ErrorDisconnect(SBServerList *list)
{
  int received;
  char *prefix;
  char *text;
  char *prefixAgain;
  unsigned int prefixLength;
  unsigned int textStart;

  received = list->inBufferLength;
  if ( received > 0 )
  {
    prefix = gQueryErrorPrefix;
    if ( received > strlen(gQueryErrorPrefix) )
    {
      text = list->inBuffer;
      prefixAgain = gQueryErrorPrefix;
      prefixLength = strlen(gQueryErrorPrefix);
      if ( strncmp(text, prefixAgain, prefixLength) == 0 )
      {
        textStart = strlen(prefix);
        CallSBSetLastListErrorPtr(list, text + textStart);
        list->callback(list, SB_LIST_QUERY_ERROR, gSBNullServer, list->instance);
      }
    }
  }
  list->callback(list, SB_LIST_DISCONNECTED, gSBNullServer, list->instance);
  return SBServerListDisconnect(list);
}

/* Appends one byte to a request and counts it. */
void BufferAddByte(u8 **cursor, u32 value, int *length)
{
    u8 *at = *cursor;
    *at = value;
    *length = *length + 1;
    *cursor = *cursor + 1;
}

/* Appends bytes to a request and counts them. */
u8 *BufferAddData(u8 **cursor, u8 *data, int size, int *length)
{
  u8 *end;

  memcpy(*cursor, data, size);
  *length += size;
  end = *cursor + size;
  *cursor = end;
  return end;
}

/* Frees the names of the keys that the servers of the list report. */
int FreeKeyList(SBServerList *list)
{
  int result;
  int i;
  char **name;

  result = (int)list->keyList;
  if ( result != 0 )
  {
    i = 0;
    if ( ArrayLength(result) > 0 )
    {
      do
      {
        name = (char **)ArrayNth(list->keyList, i);
        SBReleaseStr(list, *name);
        ++i;
      }
      while ( i < ArrayLength(list->keyList) );
    }
    ArrayFree(list->keyList);
    list->keyList = 0;
    return 0;
  }
  return result;
}

void SBSetLastListErrorPtr(SBServerList *list, char *error)
{
    list->lastError = error;
}

/* Why the last call below returned no request (SAKE_START_*). */
u32 sakeGetStartRequestResult(SakeState *sake)
{
    return sake->startRequestResult;
}

/* The requests to the sake data base. Each starts one and returns it; the
 * callback gets the result. */
int sakeCreateRecord(SakeState *sake, SakeCreateRecordInput *input, void *callback, void *userData)
{
  return sakeiRunRequest(sake, input, callback, userData, SAKE_REQUEST_CREATE_RECORD, sakeiStartCreateRecordRequest);
}

int sakeUpdateRecord(SakeState *sake, SakeUpdateRecordInput *input, void *callback, void *userData)
{
  return sakeiRunRequest(sake, input, callback, userData, SAKE_REQUEST_UPDATE_RECORD, sakeiStartUpdateRecordRequest);
}

int sakeDeleteRecord(SakeState *sake, SakeDeleteRecordInput *input, void *callback, void *userData)
{
  return sakeiRunRequest(sake, input, callback, userData, SAKE_REQUEST_DELETE_RECORD, sakeiStartDeleteRecordRequest);
}

int sakeSearchForRecords(SakeState *sake, SakeSearchForRecordsInput *input, void *callback, void *userData)
{
  return sakeiRunRequest(sake, input, callback, userData, SAKE_REQUEST_SEARCH_FOR_RECORDS,
                         sakeiStartSearchForRecordsRequest);
}

int sakeGetMyRecords(SakeState *sake, SakeGetMyRecordsInput *input, void *callback, void *userData)
{
  return sakeiRunRequest(sake, input, callback, userData, SAKE_REQUEST_GET_MY_RECORDS, sakeiStartGetMyRecordsRequest);
}

int sakeGetSpecificRecords(SakeState *sake, SakeGetSpecificRecordsInput *input, void *callback, void *userData)
{
  return sakeiRunRequest(sake, input, callback, userData, SAKE_REQUEST_GET_SPECIFIC_RECORDS,
                         sakeiStartGetSpecificRecordsRequest);
}

/* Maps the file server's result codes it does not know to one value. */
int sakeiParseFileResult(int result)
{
  if ( result >= SAKE_FILE_RESULT_UNKNOWN_ERROR )
    return SAKE_FILE_RESULT_UNKNOWN_ERROR;
  return result;
}

/* Builds the request and sends it; returns a SAKE_START_* value. */
int sakeiStartRequest(SakeRequest *request, SakeRequestInfo *info)
{
  int result;

  request->info = info;
  result = sakeiSetupRequest(request);
  if ( result == SAKE_START_SUCCESS )
  {
    sakeiExecuteRequest(request);
    return SAKE_START_SUCCESS;
  }
  return result;
}

/* Input checks, one for each kind of request; they return SAKE_START_*. */
int sakeiUpdateRecordValidateInput(SakeRequest *request)
{
  SakeUpdateRecordInput *input;
  int fieldCount;
  SakeField *fields;

  input = (SakeUpdateRecordInput *)request->input;
  if ( input->tableId == 0 )
    return SAKE_START_BAD_TABLE_ID;
  fieldCount = input->fieldCount;
  if ( fieldCount <= 0 )
    return SAKE_START_BAD_NUM_FIELDS;
  fields = input->fields;
  if ( fields != 0 )
    return sakeiValidateRequestFields(fields, fieldCount);
  else
    return SAKE_START_BAD_FIELDS;
}

int sakeiDeleteRecordValidateInput(SakeRequest *request)
{
  if ( ((SakeDeleteRecordInput *)request->input)->tableId != 0 )
    return SAKE_START_SUCCESS;
  else
    return SAKE_START_BAD_TABLE_ID;
}

int sakeiSearchForRecordsValidateInput(SakeRequest *request)
{
  SakeSearchForRecordsInput *input;
  int fieldCount;
  char **fieldNames;

  input = (SakeSearchForRecordsInput *)request->input;
  if ( input->tableId == 0 )
    return SAKE_START_BAD_TABLE_ID;
  fieldCount = input->fieldCount;
  if ( fieldCount <= 0 )
    return SAKE_START_BAD_NUM_FIELDS;
  fieldNames = input->fieldNames;
  if ( fieldNames == 0 )
    return SAKE_START_BAD_FIELDS;
  if ( input->offset < 0 )
    return SAKE_START_BAD_OFFSET;
  if ( input->maxRecords > 0 )
    return sakeiValidateRequestFieldNames(fieldNames, fieldCount);
  return SAKE_START_BAD_MAX;
}

int sakeiGetMyRecordsValidateInput(SakeRequest *request)
{
  SakeGetMyRecordsInput *input;
  int fieldCount;
  char **fieldNames;

  input = (SakeGetMyRecordsInput *)request->input;
  if ( input->tableId == 0 )
    return SAKE_START_BAD_TABLE_ID;
  fieldCount = input->fieldCount;
  if ( fieldCount <= 0 )
    return SAKE_START_BAD_NUM_FIELDS;
  fieldNames = input->fieldNames;
  if ( fieldNames != 0 )
    return sakeiValidateRequestFieldNames(fieldNames, fieldCount);
  else
    return SAKE_START_BAD_FIELDS;
}

int sakeiGetSpecificRecordsValidateInput(SakeRequest *request)
{
  SakeGetSpecificRecordsInput *input;
  int fieldCount;
  char **fieldNames;

  input = (SakeGetSpecificRecordsInput *)request->input;
  if ( input->tableId == 0 )
    return SAKE_START_BAD_TABLE_ID;
  if ( input->recordIdCount <= 0 )
    return SAKE_START_BAD_NUM_RECORD_IDS;
  if ( input->recordIds == 0 )
    return SAKE_START_BAD_RECORD_IDS;
  fieldCount = input->fieldCount;
  if ( fieldCount <= 0 )
    return SAKE_START_BAD_NUM_FIELDS;
  fieldNames = input->fieldNames;
  if ( fieldNames != 0 )
    return sakeiValidateRequestFieldNames(fieldNames, fieldCount);
  else
    return SAKE_START_BAD_FIELDS;
}

int sakeiGetRandomRecordValidateInput(SakeRequest *request)
{
  SakeGetRandomRecordInput *input;
  int fieldCount;
  char **fieldNames;

  input = (SakeGetRandomRecordInput *)request->input;
  if ( input->tableId == 0 )
    return SAKE_START_BAD_TABLE_ID;
  fieldCount = input->fieldCount;
  if ( fieldCount <= 0 )
    return SAKE_START_BAD_NUM_FIELDS;
  fieldNames = input->fieldNames;
  if ( fieldNames != 0 )
    return sakeiValidateRequestFieldNames(fieldNames, fieldCount);
  else
    return SAKE_START_BAD_FIELDS;
}
