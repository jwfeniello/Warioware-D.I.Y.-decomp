/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CanStartNdRequest main_02025148_usa_ast
/* NAMES END */
#include "wwdiy/transfer_worker.h"

/* Whether operation B (Nintendo download) can take a request: no ND call
 * waits for its callback, no stop is pending, operation B runs and no
 * earlier request failed. The empty branches are the retail shape. */
int CanStartNdRequest(TransferWorker *worker)
{
  unsigned char busy;
  unsigned char running;
  unsigned char failed;
  busy = worker->ndBusy;
  if (((unsigned int) busy) == ((unsigned int) 0))
  {
    ;
  }
  if ((!(((unsigned int) busy) == ((unsigned int) 0))) || (((unsigned int) worker->operationBPending) != ((unsigned int) 0)))
  {
    return 0;
  }
  running = worker->operationB.running;
  if (((unsigned int) running) == ((unsigned int) 0))
  {
    return 0;
  }
  failed = worker->ndFailed;
  if (((unsigned int) failed) == ((unsigned int) 0))
  {
  }
  else
  {
  }
  return (((unsigned int) failed) == ((unsigned int) 0)) ? (1) : (0);
}
