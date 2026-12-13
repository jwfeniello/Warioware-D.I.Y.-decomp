/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OnServersUpdated main_020245a0_usa_call_args
#define IsWorkerEntryFlagSet target_02024ba8
#define TransferAssertFailed target_02020b8c
/* NAMES END */
#include "wwdiy/transfer_worker.h"

extern int IsWorkerEntryFlagSet();
extern int target_02218e64();      /* probably DWC_GetFriendStatus */
extern void TransferAssertFailed(int);

/* DWC_UpdateServersAsync's update callback (error, isChanged, param): if
 * the server update is in flight, marks it answered with the error; a
 * changed friend list raises the notice for the game. Then it reads the
 * status (and status string) of every friend IsWorkerEntryFlagSet
 * selects into friendFlags and friendData. */
void OnServersUpdated(int error, int changed, TransferWorker *worker)
{
  unsigned int dataSize;
  int i;
  unsigned char *data;
  unsigned char *statusString;

  if (worker == 0)
    TransferAssertFailed(0x1698U);
  if (worker->slots[1].started != 0)
  {
    worker->slots[1].answered = 1;
    worker->slots[1].value = error;
    if (changed != 0)
    {
      worker->notice = 1;
      worker->noticeChanged = 1;
    }
    dataSize = worker->config.friendDataSize;
    if (worker->friendFlags == 0)
      TransferAssertFailed(0x16abU);
    for (i = 0; i < (int)worker->friendCount; ++i)
    {
      if (IsWorkerEntryFlagSet(worker, i) != 0)
      {
        data = worker->friendData;
        if (data != 0)
          statusString = data + dataSize * i;
        else
          statusString = 0;
        worker->friendFlags[i] = target_02218e64((unsigned int)worker->friends + 12 * i, statusString);
      }
    }
  }
}
