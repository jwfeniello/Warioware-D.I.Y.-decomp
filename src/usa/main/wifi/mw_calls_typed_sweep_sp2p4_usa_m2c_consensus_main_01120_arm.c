/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartMyRecords main_02025980_usa_m2c_consensus_sweep_sp2p4_natural
#define StartMyRecordIds main_020259e0_usa_m2c_consensus_sweep_sp2p4_natural
#define StartUploadToRecord main_02025a54_usa_m2c_consensus_sweep_sp2p4_byte
#define StartUpload main_02025ac0_usa_m2c_consensus_sweep_sp2p4_natural
#define StartDownload main_02025bb8_usa_m2c_consensus_sweep_sp2p4_natural
#define CanStartStorageRequest target_02025d0c
#define FinishStorageStart target_02025d84
#define DWC_GdbGetMyRecordsAsync target_0224ae98
#define DWC_GdbUploadFileAsync target_0224ad2c
#define DWC_GdbDownloadFileAsync target_0224ac38
#define OnMyRecordIds target_02025fe8
#define OnFileDownloaded target_020260d4
/* NAMES END */
#include "wwdiy/transfer_calls.h"

#define FindMyRecords DWC_GdbGetMyRecordsAsync        /* DWC_GdbGetMyRecordsAsync */
#define UploadFile DWC_GdbUploadFileAsync           /* DWC_GdbUploadFileAsync */
#define DownloadFile DWC_GdbDownloadFileAsync         /* DWC_GdbDownloadFileAsync */
#define gRecordIdFieldName target_020c0b24   /* {"recordid"} */
extern const char *gRecordIdFieldName[];

/* Storage command 5: reads the named fields of the player's own records. */
int StartMyRecords(TransferWorker *worker, const char *table,
                               const char **fieldNames, int count, void *callback,
                               void *argument)
{
    if (CanStartStorageRequest(worker) == 0) {
        return 0;
    }
    worker->storageCall = TRANSFER_STORAGE_SINGLE;
    worker->storageStartTime = worker->updatesSeen;
    return FinishStorageStart(worker, FindMyRecords(table, fieldNames, count, callback, argument));
}

/* Storage command 6: gets the ids of the player's own records, at most
 * `capacity` of them; `count` gets how many there are. */
int StartMyRecordIds(TransferWorker *worker, const char *table, int *ids,
                                    int capacity, int *count)
{
    if (CanStartStorageRequest(worker) == 0) {
        return 0;
    }
    worker->recordIds = ids;
    worker->recordIdCapacity = capacity;
    worker->recordIdCount = count;
    worker->storageCall = TRANSFER_STORAGE_SINGLE;
    worker->storageStartTime = worker->updatesSeen;
    return FinishStorageStart(worker, FindMyRecords(table, gRecordIdFieldName, 1,
                                                    OnMyRecordIds, worker));
}

/* Storage command 7: uploads a file; UpdateStorageOperation then puts its
 * id into the field `fieldName` of a record. */
int StartUploadToRecord(TransferWorker *worker, const char *table, int recordId,
                              const char *fieldName, const char *fileName, const void *data,
                              int size)
{
    if (CanStartStorageRequest(worker) == 0) {
        return 0;
    }
    worker->uploadTable = table;
    worker->uploadRecordId = recordId;
    worker->uploadFieldName = fieldName;
    worker->storageCall = TRANSFER_STORAGE_UPLOAD;
    worker->storageStartTime = worker->updatesSeen;
    return FinishStorageStart(worker, UploadFile(fileName, data, size, &worker->uploadedFileId));
}

/* Storage command 8: uploads a file; its id goes to `fileId`. */
int StartUpload(TransferWorker *worker, const char *fileName,
                                    const void *data, int size, int *fileId)
{
    if (CanStartStorageRequest(worker) == 0) {
        return 0;
    }
    worker->storageCall = TRANSFER_STORAGE_SINGLE;
    worker->storageStartTime = worker->updatesSeen;
    return FinishStorageStart(worker, UploadFile(fileName, data, size, fileId));
}

/* Storage command 10: downloads a file of `size` bytes into `buffer`. */
int StartDownload(TransferWorker *worker, int fileId, int buffer, int size)
{
    if (CanStartStorageRequest(worker) == 0) {
        return 0;
    }
    worker->downloadFileId = fileId;
    worker->downloadBuffer = buffer;
    worker->downloadSize = size;
    worker->storageCall = TRANSFER_STORAGE_SINGLE;
    worker->storageStartTime = worker->updatesSeen;
    return FinishStorageStart(worker, DownloadFile(worker->downloadFileId, worker->downloadSize, 1,
                                                   OnFileDownloaded, worker));
}
