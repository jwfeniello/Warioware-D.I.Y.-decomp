/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearTransferEvents main_02023c3c_usa_ast
/* NAMES END */
#include "wwdiy/transfer_worker.h"

/* Empties the event queue and resets the link state to 0. The loop keeps
 * the matched shape (a do-while with the index scaled into a separate
 * variable); a plain for loop compiles differently. */
void ClearTransferEvents(TransferWorker *worker)
{
  unsigned int offset;
  int i;
  int next;
  i = 0;
  do
  {
    worker->eventKind[i] = 0;
    offset = i * 4;
    next = i + 1;
    *(int *)((char *)worker->eventValue + offset) = 0;
    i = next;
  }
  while (next < TRANSFER_EVENT_SLOTS);
  worker->linkState = 0;
}
