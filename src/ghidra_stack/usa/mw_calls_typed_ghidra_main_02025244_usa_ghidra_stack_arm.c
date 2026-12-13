/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartNdFileListRequest main_02025244_usa_ghidra_stack
#define CanStartNdRequest target_02025148
#define BeginPendingOperation target_02025620
#define ClearPendingOperationFlag_02025678 target_02025678
/* NAMES END */
#include "wwdiy/transfer_worker.h"

extern int CanStartNdRequest();
extern int target_02216be0();      /* probably DWC_NdGetFileListAsync(list, offset, num) */
extern void BeginPendingOperation();
extern void ClearPendingOperationFlag_02025678();

/* Operation B request 3: fetches part of the download file list
 * (DWC_NdGetFileListAsync, probably) into `list`. A refused request (not
 * ready, no list or no count) sets ndFailed; a failed start ends the ND
 * call again. A second source of the same function as
 * src/ghidra/usa/mw_calls_typed_ghidra_main_02025244_usa_ghidra_arm.c. */
void StartNdFileListRequest(TransferWorker *worker, int list, int offset, int count)
{
  if ((CanStartNdRequest(worker) == 0 || list == 0) || count == 0) {
    worker->ndFailed = 1;
    return;
  }
  worker->ndListOffset = offset;
  worker->ndListCount = count;
  worker->ndListReady = 0;
  BeginPendingOperation(worker);
  if (target_02216be0(list, worker->ndListOffset, worker->ndListCount) == 0) {
    ClearPendingOperationFlag_02025678(worker);
    return;
  }
  return;
}
