#include "wwdiy/transfer_worker.h"

extern int CanStartNdRequest();
extern int target_02216be0();      /* probably DWC_NdGetFileListAsync(list, offset, num) */
extern void BeginNdCall();
extern void FailNdCall();

/* Operation B request 3: fetches part of the download file list
 * (DWC_NdGetFileListAsync, probably) into `list`. A refused request (not
 * ready, no list or no count) sets ndFailed; a failed start ends the ND
 * call again. */
void StartNdFileListRequest(TransferWorker *worker, int list, int offset, int count)
{
  if ((CanStartNdRequest(worker) == 0 || list == 0) || count == 0) {
    worker->ndFailed = 1;
    return;
  }
  worker->ndListOffset = offset;
  worker->ndListCount = count;
  worker->ndListReady = 0;
  BeginNdCall(worker);
  if (target_02216be0(list, worker->ndListOffset, worker->ndListCount) == 0) {
    FailNdCall(worker);
    return;
  }
  return;
}
