/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoginStep main_020240dc_usa_UpdateConnectionStages
#define DWC_GetLastError target_02215a14
#define TransferAssertFailed target_02020b8c
#define SetLocalTransferError target_020239dc
#define PollErrorFlags target_0202359c
#define MarkUserDataDirty target_020248b0
#define RefreshOwnFriendData target_02024900
#define EndLevelStep target_02023524
#define OnLoginDone target_0202453c
#define OnBuddyFriend target_02024700
#define OnFriendDeleted target_02024664
#define OnServersUpdated target_020245a0
#define OnFriendStatusChanged target_02024660
/* NAMES END */
#include "wwdiy/transfer_worker.h"

typedef void (*Callback)();
/* The two asynchronous calls of the login step, slots[0] and slots[1]. */
#define LOGIN_CALL 0
#define UPDATE_SERVERS_CALL 1

/* ov030 routines, probably NitroDWC: 0x022171ec DWC_ShutdownFriendsMatch,
 * 0x02216f68 DWC_InitFriendsMatch, 0x022175dc DWC_LoginAsync, 0x022176e4
 * DWC_UpdateServersAsync, 0x02219060 DWC_SetBuddyFriendCallback, 0x02215a14
 * the DWC error check. */
extern "C" {
void TransferAssertFailed(int), target_022171ec(),
    SetLocalTransferError(TransferWorker *, int, int), MarkUserDataDirty(TransferWorker *),
    RefreshOwnFriendData(TransferWorker *), EndLevelStep(TransferWorker *, int);
int DWC_GetLastError(int), PollErrorFlags(TransferWorker *, int, int);
void target_02216f68(void *, TransferUserData *, int, const void *, const void *, int, int,
                     TransferFriend *, unsigned);
int target_022175dc(TransferName *, int, Callback, TransferWorker *),
    target_022176e4(int, Callback, TransferWorker *, Callback, TransferWorker *, Callback,
                    TransferWorker *);
void target_02219060(Callback, TransferWorker *), OnLoginDone(), OnBuddyFriend(),
    OnFriendDeleted(), OnServersUpdated(), OnFriendStatusChanged();
}

/* The level step of the move 1 -> 2, run every update: logs in to the
 * friends-match server and then updates the friend list on the servers.
 * While a call is in flight it only waits for its callback (or drops it
 * on an error). Otherwise PollErrorFlags decides: 1 stop, 2 wait, 3 retry
 * (start the login again unless logged in). It then starts the login
 * (DWC_InitFriendsMatch + DWC_LoginAsync with the player's name) or, once
 * logged in, the server update with the buddy, status and delete
 * callbacks. When done (or stopped) it ends the move; a stop shuts the
 * friends match down, a pending refreshOwnFriend rebuilds the own friend
 * data first. */
extern "C" void LoginStep(TransferWorker *worker) {
  int start;
  int stop;
  int complete;
  int retry;
  int second;
  start = !worker->friendsMatchRunning;
  second = 0;
  if (worker->loggedIn && !worker->serversUpdated)
    second = 1;
  stop = 0;
  retry = 0;
  complete = worker->serversUpdated;
  if (worker->slots[LOGIN_CALL].started) {
    if (worker->slots[LOGIN_CALL].answered) {
      worker->slots[LOGIN_CALL].started = 0;
      worker->slots[LOGIN_CALL].answered = 0;
      if (!worker->slots[LOGIN_CALL].value)
        worker->loggedIn = 1;
      else {
        worker->friendsMatchRunning = 0;
        if (!DWC_GetLastError(0))
          TransferAssertFailed(5280);
      }
    } else if (worker->errorState && DWC_GetLastError(0)) {
      worker->slots[LOGIN_CALL].started = 0;
      worker->slots[LOGIN_CALL].answered = 0;
      if (!DWC_GetLastError(0))
        TransferAssertFailed(5296);
    }
    return;
  }
  if (worker->slots[UPDATE_SERVERS_CALL].started) {
    if (worker->slots[UPDATE_SERVERS_CALL].answered) {
      worker->slots[UPDATE_SERVERS_CALL].started = 0;
      worker->slots[UPDATE_SERVERS_CALL].answered = 0;
      if (!worker->slots[UPDATE_SERVERS_CALL].value)
        worker->serversUpdated = 1;
      else if (!DWC_GetLastError(0))
        TransferAssertFailed(5329);
    } else if (worker->errorState)
      worker->slots[UPDATE_SERVERS_CALL].started = 0;
    return;
  }
  if (!complete) {
    switch (PollErrorFlags(worker, 1, 1)) {
    case 1:
      stop = 1;
      break;
    case 2:
      return;
    case 3:
      retry = 1;
      break;
    }
    if (retry && !worker->loggedIn)
      worker->friendsMatchRunning = 0;
  }
  if (worker->slots[LOGIN_CALL].started)
    TransferAssertFailed(5393);
  if (start && !complete && !stop) {
    target_022171ec();
    target_02216f68(worker->friendsMatchControl, worker->userData, worker->config.productId,
                    worker->config.gameName, worker->config.secretKey, 0, 0, worker->friends,
                    worker->friendCount);
    worker->slots[LOGIN_CALL].started = 1;
    if (!target_022175dc(&worker->config.name, 0, OnLoginDone, worker)) {
      worker->slots[LOGIN_CALL].started = 0;
      target_022171ec();
      if (!DWC_GetLastError(0))
        SetLocalTransferError(worker, 4, 5510);
    } else
      worker->friendsMatchRunning = 1;
  }
  if (worker->slots[UPDATE_SERVERS_CALL].started)
    TransferAssertFailed(5534);
  if (second && !complete && !stop) {
    worker->serversUpdated = 0;
    worker->slots[UPDATE_SERVERS_CALL].started = 1;
    target_02219060(OnBuddyFriend, worker);
    if (!target_022176e4(0, OnServersUpdated, worker, OnFriendStatusChanged, worker,
                         OnFriendDeleted, worker)) {
      worker->slots[UPDATE_SERVERS_CALL].started = 0;
      if (!DWC_GetLastError(0))
        SetLocalTransferError(worker, 4, 5564);
    }
  }
  if (complete || stop) {
    if (stop) {
      worker->loggedIn = 0;
      worker->friendsMatchRunning = 0;
      worker->serversUpdated = 0;
      target_022171ec();
    } else if (worker->refreshOwnFriend) {
      MarkUserDataDirty(worker);
      RefreshOwnFriendData(worker);
      worker->refreshOwnFriend = 0;
    }
    EndLevelStep(worker, stop);
  }
}
