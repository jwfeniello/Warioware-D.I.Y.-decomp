/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WaitForDeviceWorker main_02007580_usa_WaitForDeviceWorker
#define OS_Sleep target_020936b0
#define OS_IsThreadTerminated target_02093410
#define OSi_ThreadInfo target_021d4680
#define GetField70 target_020936a8
#define LockCartridge target_02092b80
#define TryLockCartridge target_02092bb8
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
extern "C" {
extern int OSi_ThreadInfo[];
unsigned GetField70(int);
void OS_Sleep(int), LockCartridge(u16);
int TryLockCartridge(u16), OS_IsThreadTerminated(u8 *);
}

extern "C" void WaitForDeviceWorker(u8 *state) {
  if (!state[0x10d0])
    return;
  if (!state[0x10d1])
    return;
  while (state[0x10d1] ||
         (*(int *)(state + 0x78) && !OS_IsThreadTerminated(state + 12)))
    OS_Sleep(5);
}
