/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CommitQueuedStateTransitions main_02023464_usa_ast
/* NAMES END */
#include "wwdiy/transfer_worker.h"

/* Carries out a commit marked by QueueStateReset: moves the worker to the
 * level at the head of the queue and shifts the rest up, or, for a failed
 * move, empties the queue. Clears the waiting and commit flags. */
void CommitQueuedStateTransitions(TransferWorker *worker)
{
  int i;
  if (worker->levelCommit == 0)
  {
    return;
  }
  i = 0;
  if (worker->levelCommitClears == 0)
  {
    worker->level = worker->levelQueue[0];
    do
    {
      worker->levelQueue[i] = worker->levelQueue[i + 1];
      i += 1;
    }
    while (i < TRANSFER_LEVEL_QUEUE_SIZE - 1);
    worker->levelQueue[TRANSFER_LEVEL_QUEUE_SIZE - 1] = TRANSFER_LEVEL_NONE;
  }
  else
  {
    do
    {
      worker->levelQueue[i] = TRANSFER_LEVEL_NONE;
      i += 1;
    }
    while (i < TRANSFER_LEVEL_QUEUE_SIZE);
  }
  worker->levelStepWaiting = 0;
  worker->levelCommit = 0;
  worker->levelCommitClears = 0;
}
