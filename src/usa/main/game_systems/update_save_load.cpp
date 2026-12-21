#include "wwdiy/save.h"

#define gBackupDevice target_0219f920  // cartridge backup (save) device
extern "C" {
extern u8 gBackupDevice[];
void ValidateLastLoadedCreation(void *), FS_WaitAsync(void *), FS_CloseFile(void *),
    OS_CreateThread(void *, void (*)(void *), void *, void *, int, int),
    OS_WakeupThreadDirect(void *);
int IsLidOrWorkerIdle(void *), OS_IsThreadTerminated(void *);
}

// FSFile.stat and its busy bit (NitroSDK FS_FILE_STATUS_BUSY).
#define FS_FILE_STAT 0x0c
#define FS_FILE_STATUS_BUSY 1

// Starts the worker thread (ValidateLastLoadedCreation(arg)) on the manager's own
// stack.
#define START_WORKER()                                                        \
  OS_CreateThread(manager->thread, ValidateLastLoadedCreation, arg,                  \
                  manager->threadStack + SAVE_WORKER_STACK_SIZE,              \
                  SAVE_WORKER_STACK_SIZE, SAVE_WORKER_PRIORITY)

// Called each frame while the save manager loads: once the file read or the
// card read thread has finished, it closes the file and starts the worker
// thread on `arg`; once the thread has ended, loadState is idle again.
// Returns 1 when nothing is pending any more.
extern "C" int UpdateSaveLoad(SaveManager *manager, void *arg) {
  switch (manager->loadState) {
  case SAVE_LOAD_FILE:
    // The test is written as a 0/1 value; the plain bit test compiles
    // differently.
    if ((*(unsigned *)(manager->file + FS_FILE_STAT) & FS_FILE_STATUS_BUSY) != 0 ? 1 : 0)
      break;
    FS_WaitAsync(manager->file);
    FS_CloseFile(manager->file);
    START_WORKER();
    OS_WakeupThreadDirect(manager->thread);
    manager->loadState = SAVE_LOAD_THREAD;
    return 0;
  case SAVE_LOAD_CARD:
    if (!IsLidOrWorkerIdle(gBackupDevice))
      break;
    START_WORKER();
    OS_WakeupThreadDirect(manager->thread);
    manager->loadState = SAVE_LOAD_THREAD;
    return 0;
  case SAVE_LOAD_THREAD:
    if (!OS_IsThreadTerminated(manager->thread))
      break;
    manager->loadState = SAVE_LOAD_IDLE;
    return 1;
  default:
    return 1;
  }
  return 0;
}
