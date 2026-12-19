/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartDownloadOfRecord main_02025b18_usa_m2c_consensus_sweep_sp2p4_byte_s
#define StartGetRecords main_02025c24_usa_m2c_consensus_sweep_sp2p4_natural_s
#define StartSearchRecords main_02025c9c_usa_m2c_consensus_sweep_sp2p4_natural_s
#define CanStartStorageRequest target_02025d0c
#define FinishStorageStart target_02025d84
#define StartDeleteRecord_0224af44 target_0224af44
#define StartDeleteRecord_0224b010 target_0224b010
#define OnDownloadFileId target_02026090
/* NAMES END */
#include "wwdiy/transfer_calls.h"

#define FindRecordsById StartDeleteRecord_0224af44      /* StartDeleteRecord_0224af44 */
#define SearchRecords StartDeleteRecord_0224b010        /* StartDeleteRecord_0224b010 */

/* Storage command 9: downloads the file whose id is in a field of a
 * record. First it reads that field (OnDownloadFileId takes the
 * answer); UpdateStorageOperation then starts the download. */
int StartDownloadOfRecord(TransferWorker *worker, const char *table, int recordId,
                                        int fieldName, int buffer, int size)
{
    if (CanStartStorageRequest(worker) == 0) {
        return 0;
    }
    worker->downloadRecordId = recordId;
    worker->downloadFieldName = fieldName;
    worker->downloadFound = 0;
    worker->downloadBuffer = buffer;
    worker->downloadSize = size;
    worker->storageCall = TRANSFER_STORAGE_QUERY;
    worker->storageStartTime = worker->updatesSeen;
    return FinishStorageStart(worker,
                              FindRecordsById(table, &worker->downloadRecordId, 1,
                                              (const char **)&worker->downloadFieldName, 1,
                                              OnDownloadFileId, worker));
}

/* Storage command 11: reads the named fields of the records with the given
 * ids. */
int StartGetRecords(TransferWorker *worker, const char *table, const int *recordIds,
                             int recordCount, const char **fieldNames, int fieldCount,
                             void *callback, void *argument)
{
    if (CanStartStorageRequest(worker) == 0) {
        return 0;
    }
    worker->storageCall = TRANSFER_STORAGE_SINGLE;
    worker->storageStartTime = worker->updatesSeen;
    return FinishStorageStart(worker, FindRecordsById(table, recordIds, recordCount, fieldNames,
                                                      fieldCount, callback, argument));
}

/* Storage command 12: searches a table and reads the named fields of the
 * records found. */
int StartSearchRecords(TransferWorker *worker, const char *table, const char **fieldNames,
                             int count, const void *search, void *callback, void *argument)
{
    if (CanStartStorageRequest(worker) == 0) {
        return 0;
    }
    worker->storageCall = TRANSFER_STORAGE_SINGLE;
    worker->storageStartTime = worker->updatesSeen;
    return FinishStorageStart(worker,
                              SearchRecords(table, fieldNames, count, search, callback, argument));
}
