/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetLastConnectionState main_0202324c_usa_bounded_loops
/* NAMES END */
#include "wwdiy/transfer_worker.h"

/* The level the worker ends at: the last entry of the level queue, or the
 * current level when the queue is empty. */
int GetLastConnectionState(TransferWorker *worker)
{
  /* `last` is declared before `i`: the other order allocates the
   * registers differently. */
  int last;
  int i;

  last = worker->level;
  for (i = 0; i < TRANSFER_LEVEL_QUEUE_SIZE; i++) {
    int entry = worker->levelQueue[i];
    if (entry == TRANSFER_LEVEL_NONE)
      break;
    last = entry;
  }
  return last;
}
