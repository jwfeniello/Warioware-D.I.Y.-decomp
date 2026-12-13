/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitTransferWorker main_0202133c_usa_InitializeWorkerStorage
#define AllocWorkerBufferAligned target_020261ac
#define MI_CpuFill8 target_0209561c
#define TransferAssertFailed target_02020b8c
#define MemCopyAsm target_020956d8
#define RunBackgroundWorker target_02026130
#define OS_CreateThread target_02093140
#define CopyTransferConfig target_02022510
#define ExchangeTransferRequests target_020225b4
#define ResetTransferConnectionState target_02022f34
#define ClearTransferEvents target_02023c3c
#define PushTransferEvent target_02023d6c
#define UpdateLocalEntryState target_02024728
#define CallWorkerFreeCallback target_0202621c
#define AllocFromTransferWorker target_02026270
#define Worker_CallFreeCallback target_020262b0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/transfer_worker.h"

#define DWC_INIT_RESULT_NOERROR 0
#define DWC_INIT_RESULT_DESTROY_OTHER_SETTING 3  /* the DS's Wi-Fi settings were erased */

extern "C" {
struct Data_OS_CreateThread_arg0;
s32 AllocWorkerBufferAligned(TransferWorker *, s32);
s32 OS_CreateThread(struct Data_OS_CreateThread_arg0 *, M2C_UNK *, s32, void *,
                    s32, s32);
s32 target_02215bb4(M2C_UNK *, M2C_UNK *);
s32 target_02244cb0(void *);
void TransferAssertFailed(s32);
void CopyTransferConfig(TransferConfig *, const TransferConfig *);
void ExchangeTransferRequests(TransferWorker *);
void ResetTransferConnectionState(TransferWorker *);
void ClearTransferEvents(TransferWorker *);
void PushTransferEvent(TransferWorker *, s32, s32);
void UpdateLocalEntryState(TransferWorker *);
void RunBackgroundWorker(TransferWorker *);
void CallWorkerFreeCallback(TransferWorker *, s32);
void AllocFromTransferWorker(s32, s32);
void Worker_CallFreeCallback(void);
void MI_CpuFill8(u32, s32, u32);
void MemCopyAsm(const void *, u32, u32);
}

/* Sets the worker up once: copies the settings, runs ov030 0x02244cb0
 * (probably DWC_Init) until it returns 0, queueing event (1, 1) each time
 * it reports that the DS's settings were erased, installs the allocator
 * callbacks in ov030 (0x02215bb4), and allocates and clears the user data
 * (copied from `userData` when given), the friend records (filled from
 * `friends`, `friendCount` of them, when given), their order, flags and
 * game data, and the single records. Every buffer exists twice, once for
 * the worker and once for the status snapshot. Last it publishes the
 * first status and, unless `manualUpdates`, starts RunBackgroundWorker on
 * the worker's own thread and stack. Stops (TransferAssertFailed does not
 * return) on a buffer that already exists or a bad friend count. */
extern "C" void InitTransferWorker(
    TransferWorker *worker, const TransferConfig *config, void *userData,
    void *friends, u32 friendCount, u8 manualUpdates) {
  u32 index;
  u32 copyBytes;
  u32 bytesPerFriend;
  u32 capacity;
  u32 recordsToCopy;
  u32 available;

  u32 scratchRecord;
  u32 selfRecord;
  u32 header;
  u32 *countLimit;
  s32 workspace;
  s32 bufferSize;
  s32 entryCount;
  s32 result;
  u32 availableCount;
  s32 stackSize;
  s32 threadPriority;

  if (worker->initialized == 0) {
    ResetTransferConnectionState(worker);
    worker->initialized = 1;
    worker->manualUpdates = manualUpdates;
    CopyTransferConfig(&worker->config, config);
    ClearTransferEvents(worker);
    worker->notice = 0;
    worker->noticeChanged = 0;
    worker->statusNotice = 0;
    workspace = AllocWorkerBufferAligned(worker, TRANSFER_DWC_INIT_WORK_SIZE);
    do {
      result = target_02244cb0((void *)workspace);
      if ((result != 2) && (result == DWC_INIT_RESULT_DESTROY_OTHER_SETTING)) {
        PushTransferEvent(worker, 1, 1);
      }
    } while (result != DWC_INIT_RESULT_NOERROR);
    if (workspace != 0) {
      CallWorkerFreeCallback(worker, workspace);
    }
    target_02215bb4((s32 *)AllocFromTransferWorker, (s32 *)Worker_CallFreeCallback);
    if (worker->userData != 0) {
      TransferAssertFailed(0x4E1);
    }
    header = (u32)AllocWorkerBufferAligned(worker, sizeof(TransferUserData));
    worker->userData = (TransferUserData *)header;
    MI_CpuFill8(header, 0, sizeof(TransferUserData));
    if (userData != 0) {
      MemCopyAsm(userData, (u32)worker->userData, sizeof(TransferUserData));
    }
    if (worker->statusUserData != 0) {
      TransferAssertFailed(0x4EC);
    }
    worker->statusUserData =
        (TransferUserData *)AllocWorkerBufferAligned(worker, sizeof(TransferUserData));
    MemCopyAsm(worker->userData, (u32)worker->statusUserData, sizeof(TransferUserData));
    if (worker->friends != 0) {
      TransferAssertFailed(0x4F3);
    }
    if (worker->statusFriends != 0) {
      TransferAssertFailed(0x4F4);
    }
    if (worker->scratchFriend != 0) {
      TransferAssertFailed(0x4F5);
    }
    if ((s32)worker->config.friendCapacity <= 0) {
      TransferAssertFailed(0x4F6);
    }
    entryCount = worker->config.friendCapacity;
    worker->friendCount = (u32)entryCount;
    worker->friends = (TransferFriend *)AllocWorkerBufferAligned(worker, entryCount * sizeof(TransferFriend));
    worker->statusFriends =
        (TransferFriend *)AllocWorkerBufferAligned(worker, worker->friendCount * sizeof(TransferFriend));
    MI_CpuFill8((u32)worker->friends, 0, worker->friendCount * sizeof(TransferFriend));
    MI_CpuFill8((u32)worker->statusFriends, 0, worker->friendCount * sizeof(TransferFriend));
    scratchRecord = (u32)AllocWorkerBufferAligned(worker, sizeof(TransferFriend));
    worker->scratchFriend = (TransferFriend *)scratchRecord;
    MI_CpuFill8(scratchRecord, 0, sizeof(TransferFriend));
    worker->unknownA4 = 0;
    worker->friendOrder = (u32 *)AllocWorkerBufferAligned(worker, worker->friendCount * 4);
    worker->statusFriendOrder = (u32 *)AllocWorkerBufferAligned(worker, worker->friendCount * 4);
    for (index = 0; index < worker->friendCount; ++index) {
      worker->friendOrder[index] = index;
      worker->statusFriendOrder[index] = index;
    }
    capacity = worker->friendCount;
    if (friendCount > capacity) {
      TransferAssertFailed(0x50E);
    }
    if (friends != 0) {
      /* recordsToCopy = min(friendCount, capacity), through a pointer to
       * the smaller one as std::min does it. */
      available = worker->friendCount;
      availableCount = available;
      if (friendCount < available) {
        countLimit = &friendCount;
      } else {
        countLimit = &availableCount;
      }
      recordsToCopy = *countLimit;
      if (recordsToCopy != 0) {
        copyBytes = recordsToCopy * sizeof(TransferFriend);
        MemCopyAsm(friends, (u32)worker->friends, copyBytes);
        MemCopyAsm(friends, (u32)worker->statusFriends, copyBytes);
      }
    }
    worker->friendFlags = (u8 *)AllocWorkerBufferAligned(worker, (s32)worker->friendCount);
    worker->statusFriendFlags = (u8 *)AllocWorkerBufferAligned(worker, (s32)worker->friendCount);
    MI_CpuFill8((u32)worker->friendFlags, 0, worker->friendCount);
    MI_CpuFill8((u32)worker->statusFriendFlags, 0, worker->friendCount);
    bytesPerFriend = worker->config.friendDataSize;
    if (bytesPerFriend != 0) {
      bufferSize = worker->friendCount * bytesPerFriend;
      worker->friendData = (u8 *)AllocWorkerBufferAligned(worker, bufferSize);
      worker->statusFriendData = (u8 *)AllocWorkerBufferAligned(worker, bufferSize);
      MI_CpuFill8((u32)worker->friendData, 0, (u32)bufferSize);
      MI_CpuFill8((u32)worker->statusFriendData, 0, (u32)bufferSize);
    }
    selfRecord = (u32)AllocWorkerBufferAligned(worker, sizeof(TransferFriend));
    worker->selfFriend = (TransferFriend *)selfRecord;
    MI_CpuFill8(selfRecord, 0, sizeof(TransferFriend));
    worker->unknown9C = 0;
    worker->unknownA0 = 0;
    worker->pendingFriend = (TransferFriend *)AllocWorkerBufferAligned(worker, sizeof(TransferFriend));
    MI_CpuFill8((u32)worker->pendingFriend, 0, sizeof(TransferFriend));
    UpdateLocalEntryState(worker);
    ExchangeTransferRequests(worker);
    if (worker->manualUpdates == 0) {
      stackSize = TRANSFER_THREAD_STACK_SIZE;
      threadPriority = worker->config.threadPriority;
      /* The stack argument is the stack's top: it grows down from 0x3110. */
      OS_CreateThread((struct Data_OS_CreateThread_arg0 *)worker->thread,
                      (s32 *)RunBackgroundWorker, (s32)worker,
                      worker->stack + TRANSFER_THREAD_STACK_SIZE, stackSize, threadPriority);
    }
  }
}
