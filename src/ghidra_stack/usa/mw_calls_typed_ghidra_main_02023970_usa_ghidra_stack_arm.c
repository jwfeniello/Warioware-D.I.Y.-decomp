/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearTransferError main_02023970_usa_ghidra_stack
/* NAMES END */
#include "wwdiy/transfer_worker.h"

extern int target_02215b30();

/* Clears the worker's error unless it is fatal (states 3 and 5) or there
 * is none, and clears the DWC error too (ov030 0x02215b30, probably
 * DWC_ClearError). */
void ClearTransferError(TransferWorker *worker)
{
  int state;

  state = worker->errorState;
  if (state == TRANSFER_ERROR_FATAL || state == TRANSFER_ERROR_LOCAL_FATAL) {
    return;
  }
  if (state == TRANSFER_ERROR_NONE) {
    return;
  }
  worker->errorState = TRANSFER_ERROR_NONE;
  worker->localError = 0;
  worker->errorReported = 0;
  worker->errorDisconnects = 0;
  target_02215b30();
  return;
}
