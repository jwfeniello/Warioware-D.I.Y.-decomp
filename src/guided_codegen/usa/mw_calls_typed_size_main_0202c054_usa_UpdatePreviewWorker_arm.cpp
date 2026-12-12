/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdatePreviewWorker main_0202c054_usa_UpdatePreviewWorker
#define CallWithGlobalField target_0202d360
#define OS_CreateThread target_02093140
#define WakeThreadLocked target_020934dc
#define FS_WaitAsync target_02098dfc
#define FileResetSeekState target_02098dc0
#define IsLidOrWorkerIdle target_02007558
#define OS_IsThreadTerminated target_02093410
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 target_0219f920[];
void CallWithGlobalField(void *), FS_WaitAsync(void *), FileResetSeekState(void *),
    OS_CreateThread(void *, void (*)(void *), void *, void *, int, int),
    WakeThreadLocked(void *);
int IsLidOrWorkerIdle(void *), OS_IsThreadTerminated(void *);
}

extern "C" int UpdatePreviewWorker(u8 *p, void *arg) {
  switch (*(int *)(p + 0x28b18)) {
  case 1:
    if ((*(unsigned *)(p + 0x28b64) & 1) != 0 ? 1 : 0)
      break;
    FS_WaitAsync(p + 0x28b58);
    FileResetSeekState(p + 0x28b58);
    OS_CreateThread(p + 0x28ba0, CallWithGlobalField, arg, p + 0x29c60, 0x1000, 18);
    WakeThreadLocked(p + 0x28ba0);
    *(int *)(p + 0x28b18) = 3;
    return 0;
  case 2:
    if (!IsLidOrWorkerIdle(target_0219f920))
      break;
    OS_CreateThread(p + 0x28ba0, CallWithGlobalField, arg, p + 0x29c60, 0x1000, 18);
    WakeThreadLocked(p + 0x28ba0);
    *(int *)(p + 0x28b18) = 3;
    return 0;
  case 3:
    if (!OS_IsThreadTerminated(p + 0x28ba0))
      break;
    *(int *)(p + 0x28b18) = 0;
    return 1;
  default:
    return 1;
  }
  return 0;
}
