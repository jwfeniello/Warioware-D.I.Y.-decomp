/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartCreateRecord main_02025878_usa_m2c_consensus_sweep_sp2p4_natural
#define StartUpdateRecord main_020258d0_usa_m2c_consensus_sweep_sp2p4_natural
#define StartDeleteRecord main_02025928_usa_m2c_consensus_sweep_sp2p4_natural
#define CanStartStorageRequest target_02025d0c
#define FinishStorageStart target_02025d84
#define StartDeleteRecord_0224aa44 target_0224aa44
#define StartDeleteRecord_0224aaf0 target_0224aaf0
#define StartDeleteRecord_0224ab8c target_0224ab8c
/* NAMES END */
#include "wwdiy/transfer_calls.h"

#define CreateRecord StartDeleteRecord_0224aa44         /* StartDeleteRecord_0224aa44 */
#define DeleteRecord StartDeleteRecord_0224aaf0         /* StartDeleteRecord_0224aaf0 */
#define UpdateRecord StartDeleteRecord_0224ab8c         /* StartDeleteRecord_0224ab8c */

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
