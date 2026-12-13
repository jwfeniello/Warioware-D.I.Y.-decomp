/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckForTransferError main_02023ab0_usa_ast
#define UpdateErrorReported target_02023a14
#define SetPendingFlagFC6 target_02025320
#define SetTransferErrorState target_020239a8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/transfer_worker.h"

s32 target_02215a34(s32 *, u32 *);
s32 target_02215b30(void);
void SetTransferErrorState(TransferWorker *, s32);
void UpdateErrorReported(TransferWorker *);
void SetPendingFlagFC6(TransferWorker *);

/* Picks up a new error. With an error already set it only updates
 * errorReported (UpdateErrorReported). Otherwise reads the last DWC
 * error (ov030 0x02215a34, probably DWC_GetLastErrorEx(&code, &type)):
 * light errors are cleared (ov030 0x02215b30, probably DWC_ClearError),
 * and the others become an error state by their type; without a DWC
 * error a local error (localError 4 or 5) does the same with the error
 * type of a disconnection or a fatal error. A disconnection or local
 * disconnection also asks for a shutdown and disables operation A. The
 * error, its code and type are stored, and SetPendingFlagFC6 marks
 * operation B pending and clears its enabled flag. */
void CheckForTransferError(TransferWorker *worker)
{
  s32 errorCode;
  u32 errorType;
  s32 localError;
  s32 isError;
  s32 dwcError;
  s8 clearable;
  s8 disconnects;
  s32 state;
  if (worker->errorState != TRANSFER_ERROR_NONE)
  {
    UpdateErrorReported(worker);
    return;
  }
  isError = 0;
  state = TRANSFER_ERROR_NONE;
  errorCode = 0;
  errorType = 0;
  dwcError = target_02215a34(&errorCode, &errorType);
  if (dwcError != 0)
  {
    isError = 1;
    switch (errorType)
    {
      default:
        break;

      case TRANSFER_DWC_ETYPE_NO_ERROR:

      case TRANSFER_DWC_ETYPE_LIGHT:
        target_02215b30();
        break;

      case TRANSFER_DWC_ETYPE_SHOW_ERROR:
        state = TRANSFER_ERROR_SHOW;
        break;

      case TRANSFER_DWC_ETYPE_SHUTDOWN_GHTTP:
        state = TRANSFER_ERROR_SHOW;
        break;

      case TRANSFER_DWC_ETYPE_SHUTDOWN_ND:
        state = TRANSFER_ERROR_SHOW;
        break;

      case TRANSFER_DWC_ETYPE_SHUTDOWN_FM:

      case TRANSFER_DWC_ETYPE_DISCONNECT:
        worker->errorNeedsShutdown = 1U;
        worker->operationA.enabled = 0;
        state = TRANSFER_ERROR_DISCONNECT;
        break;

      case TRANSFER_DWC_ETYPE_FATAL:
        state = TRANSFER_ERROR_FATAL;
        break;

    }

  }
  else
  {
    localError = worker->localError;
    if (localError != 0)
    {
      isError = 1;
      switch (localError)
      {
        case TRANSFER_ERROR_LOCAL_DISCONNECT:
          worker->errorNeedsShutdown = 1U;
          worker->operationA.enabled = 0;
          errorCode = 0;
          errorType = TRANSFER_DWC_ETYPE_DISCONNECT;
          state = TRANSFER_ERROR_LOCAL_DISCONNECT;
          break;

        case TRANSFER_ERROR_LOCAL_FATAL:
          errorCode = 0;
          errorType = TRANSFER_DWC_ETYPE_FATAL;
          state = TRANSFER_ERROR_LOCAL_FATAL;
          break;

        default:
          state = TRANSFER_ERROR_SHOW;
          break;

      }

    }
  }
  if (isError != 0)
  {
    if (worker->errorNeedsShutdown == 0)
    {
      clearable = 1;
    }
    else
    {
      clearable = 0;
    }
    worker->errorClearable = clearable;
    if (state != TRANSFER_ERROR_NONE)
    {
      worker->dwcError = dwcError;
      worker->errorCode = errorCode;
      worker->errorType = errorType;
      if (!((state != TRANSFER_ERROR_DISCONNECT) && (state != TRANSFER_ERROR_LOCAL_DISCONNECT)))
      {
        disconnects = 1;
      }
      else
      {
        disconnects = 0;
      }
      worker->errorDisconnects = disconnects;
      SetTransferErrorState(worker, state);
      UpdateErrorReported(worker);
      SetPendingFlagFC6(worker);
      worker->unknownFC7 = 0;
    }
  }
}
