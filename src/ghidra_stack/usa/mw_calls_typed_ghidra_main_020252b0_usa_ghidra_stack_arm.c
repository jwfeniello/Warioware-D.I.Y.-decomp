/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartNdFileRequest main_020252b0_usa_ghidra_stack
#define CanStartNdRequest target_02025148
#define TransferAssertFailed target_02020b8c
#define BeginPendingOperation target_02025620
#define ClearPendingOperationFlag_02025678 target_02025678
/* NAMES END */
#include "wwdiy/transfer_worker.h"

extern int CanStartNdRequest();
extern int target_02216c28();      /* probably DWC_NdGetFileAsync(info, buffer, size) */
extern void TransferAssertFailed();
extern void BeginPendingOperation();
extern void ClearPendingOperationFlag_02025678();

/* Operation B request 4: downloads one file (DWC_NdGetFileAsync,
 * probably) into a buffer of at least 0x80 bytes. A refused request sets
 * ndFailed; a failed start ends the ND call again. */
void StartNdFileRequest(TransferWorker *worker, int fileInfo, int buffer, unsigned int size)
{
  if (size < 0x80) {
    TransferAssertFailed(0x1a82);
  }
  if (CanStartNdRequest(worker) == 0 || fileInfo == 0) {
    worker->ndFailed = 1;
    return;
  }
  BeginPendingOperation(worker);
  if (target_02216c28(fileInfo, buffer, size) == 0) {
    ClearPendingOperationFlag_02025678(worker);
    return;
  }
  return;
}
