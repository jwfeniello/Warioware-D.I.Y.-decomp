/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WaitForDeviceWorker main_02007580_usa_WaitForDeviceWorker
#define OS_Sleep target_020936b0
#define OS_IsThreadTerminated target_02093410
/* NAMES END */
#include "wwdiy/system.h"
typedef unsigned char u8;
typedef unsigned short u16;
extern "C" {
void OS_Sleep(int);
int OS_IsThreadTerminated(void *);
}

/* If the device is ready and a worker request runs, sleeps in 5 ms steps
 * until the request is done and the worker thread, if it was created, has
 * ended. */
extern "C" void WaitForDeviceWorker(BackupDevice *device) {
  if (!device->ready)
    return;
  if (!device->busy)
    return;
  while (device->busy ||
         (device->threadId && !OS_IsThreadTerminated(device->thread)))
    OS_Sleep(BACKUP_SLEEP_MS);
}
