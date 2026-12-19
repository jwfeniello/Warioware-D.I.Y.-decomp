/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DismissTransferError main_02021ac4_usa_call
#define QueueCreateRecord main_020223ec_usa_body
#define QueueUpdateRecord main_02022410_usa_body
#define QueueMyRecords main_02022434_usa_body
#define QueueUpload main_02022460_usa_body
#define QueueDownload main_02022484_usa_body
#define QueueGetRecords main_020224a0_usa_body
#define QueueSearchRecords main_020224dc_usa_body
#define OnFriendStatusChanged main_02024660_usa_call
#define RequestNdStop main_02025320_usa
#define CreateTransferWorker main_020262ec_usa_call
#define GetTransferWorkerHolder main_020263a8_usa
#define GetTransferHolder main_020263b8_usa_call
#define Transfer_RunWfcSetup main_020263d8_usa_call
#define Transfer_IsUserDataDirty main_02026428_usa_body
#define Transfer_ClearUserDataDirty main_02026438_usa_body
#define Transfer_IsLevelBusy main_0202644c_usa_body
#define Transfer_GetLinkLevel main_0202645c_usa_body
#define Transfer_IsOnline main_0202648c_usa_body
#define Transfer_IsOffline main_0202649c_usa_body
#define Transfer_GetErrorState main_02026504_usa_body
#define Transfer_GetErrorCode main_02026514_usa_body
#define Transfer_GetErrorClass main_02026524_usa_body
#define Transfer_GetEvent main_0202655c_usa
#define gTransferWorkerHolder target_021a2b38
#define ClearTransferEvents target_02023c3c
#define OperatorNew target_02002840
#define ConstructTransferWorker target_02020e00
#define RunWfcSetupUtility target_020211f4
/* NAMES END */
#include "wwdiy/transfer_calls.h"

/* The game has shown the reported error: asks the worker to forget it, and
 * when it is offline drops the open questions of the dialogue too. */
void DismissTransferError(TransferWorker *worker)
{
  worker->reqCancelError = 1;
  if (worker->statusIdle != 0)
    ClearTransferEvents(worker);
}

/* ---- Requests to the online storage ----
 * Each stores one command for the worker (enum TransferCommand) with its
 * arguments; the worker's next update carries it out
 * (ExchangeTransferRequests). */

/* Create a record in `table`; its id goes to `recordId`. */
void QueueCreateRecord(TransferWorker *worker, int table, int fields, int count,
                         int recordId)
{
  worker->reqCommand = TRANSFER_COMMAND_CREATE_RECORD;
  worker->reqCommandArgs[0] = table;
  worker->reqCommandArgs[1] = fields;
  worker->reqCommandArgs[2] = count;
  worker->reqCommandArgs[3] = recordId;
}

/* Change fields of a record. */
void QueueUpdateRecord(TransferWorker *worker, int table, int recordId, int fields,
                         int count)
{
  worker->reqCommand = TRANSFER_COMMAND_UPDATE_RECORD;
  worker->reqCommandArgs[0] = table;
  worker->reqCommandArgs[1] = recordId;
  worker->reqCommandArgs[2] = fields;
  worker->reqCommandArgs[3] = count;
}

/* Read the named fields of the player's own records. */
void QueueMyRecords(TransferWorker *worker, int table, int fieldNames, int count,
                       int callback, int argument)
{
  worker->reqCommand = TRANSFER_COMMAND_MY_RECORDS;
  worker->reqCommandArgs[0] = table;
  worker->reqCommandArgs[1] = fieldNames;
  worker->reqCommandArgs[2] = count;
  worker->reqCommandArgs[3] = callback;
  worker->reqCommandArgs[4] = argument;
}

/* Upload a file; its id goes to `fileId`. */
void QueueUpload(TransferWorker *worker, int fileName, int data, int size,
                         int fileId)
{
  worker->reqCommand = TRANSFER_COMMAND_UPLOAD;
  worker->reqCommandArgs[0] = fileName;
  worker->reqCommandArgs[1] = data;
  worker->reqCommandArgs[2] = size;
  worker->reqCommandArgs[3] = fileId;
}

/* Download a file of exactly `size` bytes into `buffer`. */
void QueueDownload(TransferWorker *worker, int fileId, int buffer, int size)
{
  worker->reqCommand = TRANSFER_COMMAND_DOWNLOAD;
  worker->reqCommandArgs[0] = fileId;
  worker->reqCommandArgs[1] = buffer;
  worker->reqCommandArgs[2] = size;
}

/* Read the named fields of the records with the given ids. */
void QueueGetRecords(TransferWorker *worker, int table, int recordIds,
                              int recordCount, int fieldNames, int fieldCount,
                              int callback, int argument)
{
  worker->reqCommand = TRANSFER_COMMAND_GET_RECORDS;
  worker->reqCommandArgs[0] = table;
  worker->reqCommandArgs[1] = recordIds;
  worker->reqCommandArgs[2] = recordCount;
  worker->reqCommandArgs[3] = fieldNames;
  worker->reqCommandArgs[4] = fieldCount;
  worker->reqCommandArgs[5] = callback;
  worker->reqCommandArgs[6] = argument;
}

/* Search `table` and read the named fields of the records found. */
void QueueSearchRecords(TransferWorker *worker, int table, int fieldNames,
                                int count, int search, int callback, int argument)
{
  worker->reqCommand = TRANSFER_COMMAND_SEARCH_RECORDS;
  worker->reqCommandArgs[0] = table;
  worker->reqCommandArgs[1] = fieldNames;
  worker->reqCommandArgs[2] = count;
  worker->reqCommandArgs[3] = search;
  worker->reqCommandArgs[4] = callback;
  worker->reqCommandArgs[5] = argument;
}

/* The login's friend status callback: the worker does not use it. */
void OnFriendStatusChanged(void)
{
}

/* Switches the download library (NinSoft Store) off and marks the change
 * as pending, so that the game sees it as busy. */
void RequestNdStop(TransferWorker *worker)
{
  worker->operationBPending = 1;
  worker->operationB.enabled = 0;
}

/* ---- The holder the game uses for the worker ---- */

/* Allocates and constructs the worker and puts it in the holder. */
TransferWorker **CreateTransferWorker(TransferWorker **holder)
{
  TransferWorker *worker = OperatorNew(sizeof(TransferWorker));

  if (worker != 0)
    worker = ConstructTransferWorker(worker);
  *holder = worker;
  return holder;
}

/* Both return the holder of the worker, 0 before it is created. */
TransferWorker **GetTransferWorkerHolder(void)
{
  return gTransferWorkerHolder;
}

TransferWorker **GetTransferHolder(void)
{
  return gTransferWorkerHolder;
}

/* Runs the DS's own Nintendo WFC setup screens. */
void Transfer_RunWfcSetup(TransferWorker **holder, const TransferConfig *config,
                                int language, int region, int atSettings)
{
  RunWfcSetupUtility(*holder, config, language, region, atSettings);
}

/* Whether the Wi-Fi user data changed and has to be saved. */
int Transfer_IsUserDataDirty(TransferWorker **holder)
{
  return (*holder)->statusUserDataDirty;
}

/* The game has saved the user data. */
void Transfer_ClearUserDataDirty(TransferWorker **holder)
{
  (*holder)->statusUserDataDirty = 0;
}

/* Whether the worker is connecting or disconnecting. */
int Transfer_IsLevelBusy(TransferWorker **holder)
{
  return (*holder)->statusLevelBusy;
}

/* The signal strength, 0-3. */
int Transfer_GetLinkLevel(TransferWorker **holder)
{
  return (*holder)->statusLinkLevel;
}

/* Whether the player is online. */
int Transfer_IsOnline(TransferWorker **holder)
{
  return (*holder)->statusSessionReady;
}

/* Whether the worker is offline with nothing to do. */
int Transfer_IsOffline(TransferWorker **holder)
{
  return (*holder)->statusIdle;
}

/* The reported error: its state (enum TransferErrorState, 0 none), its
 * number for "(Error Code: ...)" and its class, which selects the message
 * the Center shows. */
int Transfer_GetErrorState(TransferWorker **holder)
{
  return (*holder)->statusErrorState;
}

int Transfer_GetErrorCode(TransferWorker **holder)
{
  return (*holder)->statusErrorCode;
}

int Transfer_GetErrorClass(TransferWorker **holder)
{
  return (*holder)->statusErrorClass;
}

/* The dialogue event to show next (enum TransferEvent, 0 none). */
int Transfer_GetEvent(TransferWorker **holder)
{
  return (*holder)->eventKind[0];
}
