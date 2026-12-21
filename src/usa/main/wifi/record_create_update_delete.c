#include "wwdiy/transfer_calls.h"

#define CreateRecord DWC_GdbCreateRecordAsync         /* DWC_GdbCreateRecordAsync */
#define DeleteRecord DWC_GdbDeleteRecordAsync         /* DWC_GdbDeleteRecordAsync */
#define UpdateRecord DWC_GdbUpdateRecordAsync         /* DWC_GdbUpdateRecordAsync */

/* Storage command 1: creates a record in `table` with the given fields; its
 * id goes to `recordId`. Like the others it returns whether the request was
 * started; its start time is for the timeout. */
int StartCreateRecord(TransferWorker *worker, const char *table,
                                const TransferField *fields, int count, int *recordId)
{
    if (CanStartStorageRequest(worker) == 0) {
        return 0;
    }
    worker->storageCall = TRANSFER_STORAGE_SINGLE;
    worker->storageStartTime = worker->updatesSeen;
    return FinishStorageStart(worker, CreateRecord(table, fields, count, recordId));
}

/* Storage command 2: changes fields of a record. */
int StartUpdateRecord(TransferWorker *worker, const char *table, int recordId,
                                const TransferField *fields, int count)
{
    if (CanStartStorageRequest(worker) == 0) {
        return 0;
    }
    worker->storageCall = TRANSFER_STORAGE_SINGLE;
    worker->storageStartTime = worker->updatesSeen;
    return FinishStorageStart(worker, UpdateRecord(table, recordId, fields, count));
}

/* Storage command 3: deletes a record. */
int StartDeleteRecord(TransferWorker *worker, const char *table, int recordId)
{
    if (CanStartStorageRequest(worker) == 0) {
        return 0;
    }
    worker->storageCall = TRANSFER_STORAGE_SINGLE;
    worker->storageStartTime = worker->updatesSeen;
    return FinishStorageStart(worker, DeleteRecord(table, recordId));
}
