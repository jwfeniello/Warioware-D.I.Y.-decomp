/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseWorkerResources main_0202178c_usa_ReleaseWorkerResources
#define FreeWorkerPtrIfSet_020219a8 target_020219a8
#define FreeWorkerPtrIfSet_02021984 target_02021984
#define OS_Sleep target_020936b0
#define OS_IsThreadTerminated target_02093410
#define FreeWorkerPtrIfSet_02021960 target_02021960
#define FreeWorkerPtrIfSet_0202193c target_0202193c
#define CheckWorkerReleased target_02022cec
#define DisableIrq target_02094b6c
#define RequestWorkerUpdate target_02020fe4
#define SetIrqDisableBit target_02094b80
#define WakeThreadLocked target_020934dc
#define ClearWorkerSlots target_02023c3c
/* NAMES END */
typedef unsigned char uchar;
extern "C" {
int CheckWorkerReleased(uchar *), OS_IsThreadTerminated(uchar *), DisableIrq();
void RequestWorkerUpdate(uchar *), OS_Sleep(int), SetIrqDisableBit(int),
    WakeThreadLocked(uchar *), ClearWorkerSlots(uchar *);
void FreeWorkerPtrIfSet_020219a8(uchar *, int *), FreeWorkerPtrIfSet_02021984(uchar *, int *),
    FreeWorkerPtrIfSet_02021960(uchar *, int *), FreeWorkerPtrIfSet_0202193c(uchar *, int *);
}
struct InterruptGuard {
  int saved;
  InterruptGuard() : saved(DisableIrq()) {}
  ~InterruptGuard() { SetIrqDisableBit(saved); }
};

extern "C" void ReleaseWorkerResources(uchar *state) {
  uchar workerStopped;
  int status;

  if (state[0x0] != '\0') {
    if (state[0x1] == '\0') {
      while (status = CheckWorkerReleased(state), status == 0) {
        RequestWorkerUpdate(state);
        OS_Sleep(10);
      }
    }
    if (state[0x1] == '\0') {
      {
        InterruptGuard guard;
        state[0x3112] = '\x01';
      }
      while (status = OS_IsThreadTerminated((state + 0x1050)), status == 0) {
        {
          InterruptGuard guard;
          workerStopped = state[0x3111];
        }
        if (workerStopped != '\0')
          break;
        OS_Sleep(1);
      }
      while (status = OS_IsThreadTerminated((state + 0x1050)), status == 0) {
        WakeThreadLocked((state + 0x1050));
        OS_Sleep(1);
      }
      state[0x3112] = '\0';
    }
    FreeWorkerPtrIfSet_020219a8(state, (int *)(state + 0x98));
    FreeWorkerPtrIfSet_020219a8(state, (int *)(state + 0x94));
    FreeWorkerPtrIfSet_020219a8(state, (int *)(state + 0x90));
    FreeWorkerPtrIfSet_02021984(state, (int *)(state + 0x88));
    FreeWorkerPtrIfSet_02021984(state, (int *)(state + 0x84));
    FreeWorkerPtrIfSet_02021960(state, (int *)(state + 0x80));
    FreeWorkerPtrIfSet_020219a8(state, (int *)(state + 0x7c));
    *(int *)(state + 0x8c) = 0;
    FreeWorkerPtrIfSet_0202193c(state, (int *)(state + 0x78));
    FreeWorkerPtrIfSet_0202193c(state, (int *)(state + 0x31c0));
    FreeWorkerPtrIfSet_02021984(state, (int *)(state + 0x31d8));
    FreeWorkerPtrIfSet_02021984(state, (int *)(state + 0x31d4));
    FreeWorkerPtrIfSet_02021960(state, (int *)(state + 0x31d0));
    FreeWorkerPtrIfSet_020219a8(state, (int *)(state + 0x31cc));
    state[0x0] = '\0';
    state[0x1] = '\0';
    ClearWorkerSlots(state);
  }
  return;
}
