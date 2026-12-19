/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Transfer_Init main_020263f0_usa_call
#define InitTransferWorker target_0202133c
/* NAMES END */
#include "wwdiy/transfer_calls.h"

void InitTransferWorker(TransferWorker *worker, const TransferConfig *config,
                     const TransferUserData *userData, const TransferFriend *friends,
                     unsigned friendCount, unsigned char manualUpdates);

/* InitTransferWorker for the worker in the holder: the game starts the
 * Wi-Fi worker with its settings and the user data and friends of the save. */
void Transfer_Init(TransferWorker **holder, const TransferConfig *config,
                                     const TransferUserData *userData,
                                     const TransferFriend *friends, unsigned friendCount,
                                     unsigned char manualUpdates)
{
  InitTransferWorker(*holder, config, userData, friends, friendCount, manualUpdates);
}
